#include "stdafx.h"
#include <map>
// (Sanctuary) PortalView.cpp -- the option "Personalized portals": a town portal shows the place it leads to.
//
// Pictures: Missiles\PortalView\*.PVW in Sanctuary.mor, made by tools/pack_portal_views.py (the format is described there):
//   TOWN      a portal in a dungeon
//   D<n>      a portal in town to level n (enums.h DUN_...); a new file is enough to give a level its own picture
//   B<b>_<v>  every other level: biome b (DUNGEON_TYPE), v = the one of its four pictures whose palette is the closest to the
//             palette of the level (ViewPalettes). Chosen on the level itself and kept in Portal::infoFlags, see PortalInfo.cpp
// each with _Y (yellow flames) or _B (blue). Without the file the portal looks as always.
//
// COLOURS. The picture is an ordinary CL2 in the colours all levels share (palette 128 - 254). With Enriched Light Ultra the
// same pixels get their full colours: after the scene is drawn, PortalView_MarkPixels writes them into the unused part of
// SpriteLayerSurface (A byte = the game colour drawn there), and ResolveRow (dx_utility.cpp) takes the RGB from there wherever
// the frame still has that game colour. Whatever is drawn over the portal later has another colour, so it hides the picture
// without knowing about it. Light, night and screen effects are applied afterwards, the same for all pixels.

bool PortalTrueColour = false;	// this frame has marked pixels

namespace {
	enum { FRAME_W = 96, FRAME_H = 128, FRAMES = 16, DIRS = 2, HEADER = 8 + 256 * 4 };

	struct View {
		int x = 0, y = 0, w = 0, h = 0;			// the stored part of the frame
		PALETTEENTRY colour[ 256 ] = {};
		uchar game[ 256 ] = {};					// the same entries as game colours
		std::vector<uchar> pixels;				// DIRS * FRAMES pictures of w * h entries, 0 = transparent
		std::vector<char> cl2[ DIRS ];
		uint shown[ 256 ] = {};					// colour after gamma and contrast, A = game colour
		int gamma = 0, contrast = 0;			// ... these
		const uchar* Picture( int dir, int frame ) const { return &pixels[ size_t( dir * FRAMES + frame ) * w * h ]; }
	};
	std::map<std::string, View> Views;			// also the missing ones, with no pixels. Emptied only between levels: DECODED FRAMES in Engine.cpp

	const int ViewPalettes[ 7 ][ 3 ] = { {}, { 35, 132, 236 }, { 36, 135, 240 }, { 11, 41, 74 }, { 108, 405, 720 }, { 37, 139, 248 }, { 19, 74, 132 } }; // the fourth picture: Levels\orig_pals

	uchar* LoadOptional( const char* name, int& size )
	{
		HANDLE file;
		if( ! File_Open( (char*)name, &file, ONE_TRY ) ) return nullptr;
		File_Close( file );
		return (uchar*)LoadFile( name, &size );
	}

	bool Unpack( View& v, const uchar* data, int size )
	{
		if( size < HEADER || memcmp( data, "PVW1", 4 ) ) return false;
		v.x = data[ 4 ]; v.y = data[ 5 ]; v.w = data[ 6 ]; v.h = data[ 7 ];
		if( ! v.w || ! v.h || v.x + v.w > FRAME_W || v.y + v.h > FRAME_H ) return false;
		for( int i = 0; i < 256; ++i ){
			const uchar* const c = data + 8 + i * 4;
			v.colour[ i ] = { c[ 0 ], c[ 1 ], c[ 2 ], 0 };
			v.game[ i ] = c[ 3 ];
		}
		const int area = v.w * v.h;
		std::vector<uchar> pixels( DIRS * FRAMES * area );
		const uchar* p = data + HEADER;
		const uchar* const end = data + size;
		for( int f = 0; f < DIRS * FRAMES; ++f ){
			uchar* const d = &pixels[ f * area ];
			if( f ) memcpy( d, d - area, area );
			for( int i = 0; i < area; ){
				if( p >= end ) return false;
				int n = *p++;
				if( n < 128 ) i += n + 1;		// as in the previous picture
				else{
					n -= 127;
					if( i + n > area || p + n > end ) return false;
					memcpy( d + i, p, n );
					p += n; i += n;
				}
			}
		}
		v.pixels.swap( pixels );
		return true;
	}

	// one frame as CL2: rows from the bottom, a header with the places where rows 32, 64 and 96 begin
	void AddCl2Frame( std::vector<char>& out, const View& v, const uchar* picture )
	{
		const size_t start = out.size();
		out.resize( start + 10 );
		*(ushort*)&out[ start ] = 10;
		for( int row = 0; row < FRAME_H; ++row ){
			if( row && row % 32 == 0 ) *(ushort*)&out[ start + row / 32 * 2 ] = ushort( out.size() - start );
			const int y = FRAME_H - 1 - row - v.y;
			const uchar* const line = y >= 0 && y < v.h ? picture + y * v.w : nullptr;
			auto at = [ & ]( int x ){ return line && x >= v.x && x < v.x + v.w ? line[ x - v.x ] : (uchar)0; };
			for( int x = 0; x < FRAME_W; ){
				const bool isHole = ! at( x );
				int n = 1;
				while( x + n < FRAME_W && n < ( isHole ? 127 : 65 ) && ! at( x + n ) == isHole ) ++n;
				out.push_back( char( isHole ? n : 256 - n ) );
				if( ! isHole ) for( int i = 0; i < n; ++i ) out.push_back( (char)v.game[ at( x + i ) ] );
				x += n;
			}
		}
	}

	void MakeCl2( View& v )
	{
		for( int dir = 0; dir < DIRS; ++dir ){
			std::vector<char>& out = v.cl2[ dir ];
			out.resize( ( FRAMES + 2 ) * sizeof(int) );
			for( int f = 0; f <= FRAMES; ++f ){
				( (int*)out.data() )[ f + 1 ] = (int)out.size();
				if( f < FRAMES ) AddCl2Frame( out, v, v.Picture( dir, f ) );
			}
			*(int*)out.data() = FRAMES;
		}
	}

	View* GetView( const std::string& name )
	{
		const auto found = Views.find( name );
		View& v = found != Views.end() ? found->second : Views[ name ];
		if( found == Views.end() ){
			int size = 0;
			if( uchar* data = LoadOptional( ( "Missiles\\PortalView\\" + name + ".PVW" ).c_str(), size ) ){
				if( Unpack( v, data, size ) ) MakeCl2( v );
				FreeMemZero( data );
			}
		}
		return v.pixels.empty() ? nullptr : &v;
	}

	View* ViewOf( int portalIndex )
	{
		const std::string flames = BlueTownPortal || Players[ CurrentPlayerIndex ].gameChanger & BIT(GC_15_ICE_AGE) ? "_B" : "_Y"; // as SetMissileSprite
		if( Dungeon != DUN_0_TOWN ) return GetView( "TOWN" + flames );
		const Portal& portal = Portals[ portalIndex ];
		if( View* v = GetView( "D" + std::to_string( (int)portal.dungeon ) + flames ) ) return v;
		int view = ( portal.infoFlags & PIF_VIEW ) / PIF_VIEW_1;
		if( view < 1 || view > 4 ) view = 4; // not chosen: a portal from an older save
		return GetView( "B" + std::to_string( (int)Dungeons[ portal.dungeon ].graphType ) + "_" + std::to_string( view ) + flames );
	}
}

//----- (Sanctuary) -------------------------------------------------------
void PortalView_FreeAll()
{
	Views.clear();
}

//----- (Sanctuary) -------------------------------------------------------
bool PortalView_HasGfx()
{
	static const bool has = []{
		int size = 0;
		uchar* data = LoadOptional( "Missiles\\PortalView\\TOWN_Y.PVW", size );
		FreeMemZero( data );
		return size != 0;
	}();
	return has;
}

//----- (Sanctuary) -------------------------------------------------------
// the picture 1 - 4 of the biome for the current level
int PortalView_ChooseForLevel()
{
	const int biome = Dungeon->graphType;
	if( biome < DT_1_CHURCH || biome > DT_6_ABYSS ) return 4;
	int best = 4;
	i64 bestDistance = INT64_MAX;
	for( int view = 1; view <= 4; ++view ){
		char name[ 64 ];
		if( view == 4 ) sprintf( name, "Levels\\orig_pals\\L%i_1.PAL", biome );
		else sprintf( name, biome == DT_6_ABYSS ? "NLevels\\L%iData\\L%iBase%i.PAL" : "Levels\\L%iData\\L%i_%i.PAL", biome, biome, ViewPalettes[ biome ][ view - 1 ] );
		int size = 0;
		uchar* palette = LoadOptional( name, size );
		if( ! palette ) continue;
		if( size >= 768 ){
			i64 distance = 0;
			for( int i = 1; i < 128; ++i ){ // the part that differs between levels
				const int r = FilePalette[ i ].peRed - palette[ i * 3 ], g = FilePalette[ i ].peGreen - palette[ i * 3 + 1 ], b = FilePalette[ i ].peBlue - palette[ i * 3 + 2 ];
				distance += r * r + g * g + b * b;
			}
			if( distance < bestDistance ){ bestDistance = distance; best = view; }
		}
		FreeMemZero( palette );
	}
	return best;
}

//----- (Sanctuary) -------------------------------------------------------
// the animation to draw instead of the sprite of a town portal, or null
char* PortalView_Animation( const Missile& mis )
{
	if( ! PersonalizedPortals || mis.BaseMissileIndex != MI_10_TOWN_PORTAL || (uint)mis.CasterIndex >= PlayersMax_4 || (uint)mis.direction >= DIRS ) return nullptr;
	View* const v = ViewOf( mis.CasterIndex );
	return v ? v->cl2[ mis.direction ].data() : nullptr;
}

//----- (Sanctuary) -------------------------------------------------------
// after the scene is drawn: full colours for the pixels of the picture that are still visible (Enriched Light Ultra)
void PortalView_MarkPixels( const PostRenderSpriteCmd& cmd )
{
	if( Views.empty() || ! g_ARGBLighting || EnrichedLightUltraAlpha == 0 || ! SpriteLayerSurface || ! SoftSrcSurfacePtr ) return;
	View* v = nullptr;
	int dir = 0;
	for( auto& it : Views ) for( int d = 0; d < DIRS; ++d ) if( ! it.second.pixels.empty() && it.second.cl2[ d ].data() == cmd.cl2Buf ){ v = &it.second; dir = d; }
	if( ! v || cmd.frameNum < 1 || cmd.frameNum > FRAMES ) return;

	if( v->gamma != ScreenGamma || v->contrast != ScreenContrast ){
		v->gamma = ScreenGamma; v->contrast = ScreenContrast;
		PALETTEENTRY shown[ 256 ];
		ApplyGammaAndContrastToPalette( shown, v->colour, 256 );
		for( int i = 0; i < 256; ++i ) v->shown[ i ] = shown[ i ].peBlue | shown[ i ].peGreen << 8 | shown[ i ].peRed << 16 | (uint)v->game[ i ] << 24;
	}

	const uchar* const picture = v->Picture( dir, cmd.frameNum - 1 );
	for( int y = 0; y < v->h; ++y ){
		const uchar* const s = picture + y * v->w;
		uchar* const d = &WorkingSurface[ cmd.x ] + YOffsetHashTable[ cmd.y ] - ( FRAME_H - 1 - v->y - y ) * WorkingWidth + v->x; // as CL2_Draw
		if( d < WorkingSurfaceDrawBegin ) continue;
		const ptrdiff_t o = d - SoftSrcSurfacePtr;
		for( int x = 0; x < v->w; ++x ){
			const uchar game = v->game[ s[ x ] ];
			if( ! s[ x ] || ! game || d[ x ] != game ) continue; // game colour 0: black stays as it is
			if( WallOcclusionSurface && WallOcclusionSurface[ o + x ] & ( WOB_WALL | WOB_OBJECT ) ) continue;
			SpriteLayerSurface[ o + x ] = v->shown[ s[ x ] ];
			PortalTrueColour = true;
		}
	}
}
