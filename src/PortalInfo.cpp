#include "stdafx.h"
// (Sanctuary) PortalInfo.cpp -- what the description of a town portal says about the level behind it.
//
// The numbers belong to a level that is not loaded when somebody looks at the portal from town, so they
// are counted while the level is loaded and kept in Portal (11 bytes that were unused, saved with it):
//   PortalInfo_Update(false)  every tick of the game, does its work once a second
//   PortalInfo_Update(true)   the hero leaves the level in any way (InitLevelChange)
// Multiplayer: one player of a level counts for all portals that lead there and sends CMD_110_PORTALINFO
// when something changed, and every 10 seconds anyway for those who missed it.

enum { PortalInfoRange = 5, InfoTicks = 20, InfoResend = 10, ClassicLineWidth = 288, ClassicLines = 5 };

static_assert( sizeof(Portal) - offsetof(Portal, infoFlags) == sizeof(TCmdPortalInfo::info), "CMD_110_PORTALINFO does not fit Portal" );

static uchar* InfoBytes( Portal& portal ){ return &portal.infoFlags; }
static uchar ToByte( int n ){ return (uchar)( n < 0 ? 0 : n > 255 ? 255 : n ); }

//----- (Sanctuary) -------------------------------------------------------
void PortalInfo_Clear( int portalIndex )
{
	memset( InfoBytes( Portals[ portalIndex ] ), 0, sizeof(TCmdPortalInfo::info) );
}

//----- (Sanctuary) -------------------------------------------------------
static void SendInfo( int portalIndex )
{
	if( MaxCountOfPlayersInGame == 1 ) return;
	TCmdPortalInfo cmd{};
	cmd.netCmdIndex = CMD_110_PORTALINFO;
	cmd.portalIndex = (uchar)portalIndex;
	cmd.dungeon = Portals[ portalIndex ].dungeon;
	memcpy( cmd.info, InfoBytes( Portals[ portalIndex ] ), sizeof(cmd.info) );
	NetSendLoPri( (uchar*)&cmd, sizeof(cmd) );
}

//----- (Sanctuary) -------------------------------------------------------
// somebody came to a level, maybe from outside of the game: the owner of a portal tells what he knows about it
void PortalInfo_SendOwn()
{
	const Portal& portal = Portals[ CurrentPlayerIndex ];
	if( portal.open && portal.infoFlags & PIF_VALID ) SendInfo( CurrentPlayerIndex );
}

//----- (Sanctuary) -------------------------------------------------------
uint On_PORTALINFO( const TCmdPortalInfo* packet, int playerIndex )
{
	if( gbBufferMsgs == BUFFER_ON ){
		mega_add_data( playerIndex, packet, sizeof(*packet) );
	}else if( playerIndex != CurrentPlayerIndex && packet->portalIndex < PlayersMax_4 ){
		Portal& portal = Portals[ packet->portalIndex ];
		if( portal.dungeon == packet->dungeon ) memcpy( InfoBytes( portal ), packet->info, sizeof(packet->info) ); // else about an older portal
	}
	return sizeof(*packet);
}

//----- (Sanctuary) -------------------------------------------------------
// monsters that can still attack, also those that give no experience and so are not in "monsters left"
static int CountMonstersAround( int row, int col )
{
	int count = 0;
	for( int i = SummonMonsters_Count; i < MonstersCount; ++i ){
		const Monster& monster = Monsters[ MonsterIndexes[ i ] ];
		if( monster.speechIndex || monster.flag & MF_15_KILLED || monster.CurrentLife >> 6 <= 0 ) continue;
		if( monster.Row <= 1 && monster.Col <= 1 ) continue; // not on the map
		if( abs( monster.Row - row ) <= PortalInfoRange && abs( monster.Col - col ) <= PortalInfoRange ) ++count;
	}
	return count;
}

//----- (Sanctuary) -------------------------------------------------------
void PortalInfo_Update( bool force )
{
	static int ticks = 0, seconds = 0;
	if( ! force ){
		if( ++ticks < InfoTicks ) return;
		ticks = 0;
		++seconds;
	}
	if( Dungeon == DUN_0_TOWN || Players[ CurrentPlayerIndex ].lvlChanging ) return;

	bool isPortalHere = false;
	for( const Portal& portal : Portals ) isPortalHere |= portal.open && portal.dungeon == Dungeon;
	if( ! isPortalHere ) return;

	// one player counts: the first one on the level, or whoever leaves it last
	for( int i = 0; i < PlayersMax_4; ++i ){
		if( i == CurrentPlayerIndex ){
			if( force ) continue;
			break;
		}
		const Player& player = Players[ i ];
		if( MaxCountOfPlayersInGame != 1 && player.IsExists && player.dungeon == Dungeon && ! player.lvlChanging ) return;
	}

	const GroundLoot loot = CountGroundLoot();
	const int monstersLeft = GetNumberOfMonstersInDungeon();
	for( int i = 0; i < PlayersMax_4; ++i ){
		Portal& portal = Portals[ i ];
		if( ! portal.open || portal.dungeon != Dungeon ) continue;
		const Portal old = portal;
		portal.infoFlags |= PIF_VALID;
		if( ! ( portal.infoFlags & PIF_VIEW ) ) portal.infoFlags |= PortalView_ChooseForLevel() * PIF_VIEW_1;
		portal.monstersAround = ToByte( CountMonstersAround( portal.row, portal.col ) );
		portal.monstersLeft = min( monstersLeft, 1023 );
		portal.lootNormal = ToByte( loot.normal );
		portal.lootMagic = ToByte( loot.magic );
		portal.lootElixirs = ToByte( loot.elixirs );
		portal.lootBooks = ToByte( loot.books );
		portal.lootUnique = ToByte( loot.unique );
		portal.lootGold = min( loot.gold, ( 1 << 22 ) - 1 );
		if( force || seconds % InfoResend == 0 || memcmp( &old, &portal, sizeof(portal) ) ) SendInfo( i );
	}
}

//----- (Sanctuary) -------------------------------------------------------
static const char* BiomeName( DUNGEON_TYPE graphType )
{
	switch( graphType ){
	case DT_1_CHURCH  : return L( "Church" );
	case DT_2_CATACOMB: return L( "Catacombs" );
	case DT_3_CAVE    : return L( "Caves" );
	case DT_4_HELL    : return L( "Hell" );
	case DT_5_CRYPT   : return L( "Crypt" );
	case DT_6_ABYSS   : return L( "Abyss" );
	}
	return 0;
}

// for the black text field, where InfoPanel_DrawLine leaves at least 1 px between the letters
static bool IsFitting( const std::string& line )
{
	return GetTextWidth( line.c_str() ) < ClassicLineWidth && line.size() < sizeof(InfoPanel4Lines[ 0 ]);
}

//----- (Sanctuary) -------------------------------------------------------
// Header: who opened the portal, only in multiplayer. The black text field of the classic panel has room for 5 lines, so
// there the numbers share lines; the tooltip of the other panels (IsHudShaped) gives each its own.
void PortalInfo_ShowTip( int portalIndex )
{
	const Portal& portal = Portals[ portalIndex ];
	const bool isTooltip = IsHudShaped();
	char text[ 128 ];

	const bool showName = MaxCountOfPlayersInGame != 1;
	const int bodyLines = ClassicLines - showName;
	if( showName ) strcpy( InfoPanelHeader, Players[ portalIndex ].playerName );
	else InfoPanelHeader[ 0 ] = 0;
	if( Dungeon != DUN_0_TOWN ){
		sprintf( text, L( "To %s" ), LocalizedWarpNameAccusative( Dungeons[ DUN_0_TOWN ].warpName ) );
		InfoPanel_AddLine( text, true );
		return;
	}

	const BaseDungeon& level = Dungeons[ portal.dungeon ];
	const char* biome = BiomeName( level.graphType );
	sprintf( text, L( "dlvl %i" ), level.level );
	std::string place = text;
	if( biome ) ( place += ", " ) += biome;
	if( level.isQuest ){
		const std::string withName = place + ", " + LocalizedWarpName( level.warpName );
		if( isTooltip || IsFitting( withName ) ) place = withName;
		else{
			InfoPanel_AddLine( place.c_str(), true );
			place = LocalizedWarpName( level.warpName );
		}
	}else{
		sprintf( text, L( "lvl %i" ), ( level.level - 1 ) % 4 + 1 );
		( place += ' ' ) += text;
	}
	InfoPanel_AddLine( place.c_str(), true );
	if( ! ( portal.infoFlags & PIF_VALID ) ) return; // opened before this version

	const bool showLeft = DisplayMonstersLeft || GameModeType() == GAME_MODE_TYPE::IRON; // as in DrawInfoRight
	if( showLeft && ! isTooltip ){
		sprintf( text, L( "monsters near: %i, left: %i" ), portal.monstersAround, portal.monstersLeft );
		InfoPanel_AddLine( text, true );
	}else{
		sprintf( text, L( "monsters around portal: %i" ), portal.monstersAround );
		InfoPanel_AddLine( text, true );
		if( showLeft ){
			sprintf( text, L( "monsters left: %i" ), portal.monstersLeft );
			InfoPanel_AddLine( text, true );
		}
	}

	if( ! LootCount ) return;
	const int items = portal.lootNormal + portal.lootMagic + portal.lootElixirs + portal.lootBooks + portal.lootUnique;
	if( LootCount == 1 || ! items && ! portal.lootGold ){
		sprintf( text, L( "Items on ground: %i" ), items );
		InfoPanel_AddLine( text, true );
		return;
	}
	// full: the texts of DrawInfoRight; brief and letter: for the text field, where up to 6 numbers share the lines that are left
	const struct { const char* full; const char* brief; const char* letter; int count; } kinds[] = {
		{ "normal items: %i", "normal: %i"  , "N %i", portal.lootNormal    },
		{ "magic items: %i" , "magic: %i"   , "M %i", portal.lootMagic     },
		{ "elixirs: %i"     , "elixirs: %i" , "E %i", portal.lootElixirs   },
		{ "books: %i"       , "books: %i"   , "B %i", portal.lootBooks     },
		{ "unique items: %i", "unique: %i"  , "U %i", portal.lootUnique    },
		{ "gold pieces: %i" , "gold: %i"    , "G %i", (int)portal.lootGold },
	};
	if( isTooltip ){
		for( const auto& kind : kinds ){
			if( ! kind.count ) continue;
			sprintf( text, L( kind.full ), kind.count );
			InfoPanel_AddLine( text, true );
		}
		return;
	}
	for( const bool useLetters : { false, true } ){
		std::vector<std::string> lines( 1 );
		for( const auto& kind : kinds ){
			if( ! kind.count ) continue;
			sprintf( text, L( useLetters ? kind.letter : kind.brief ), kind.count );
			std::string& line = lines.back();
			const std::string longer = line.empty() ? text : line + ", " + text;
			if( line.empty() || IsFitting( longer ) ) line = longer;
			else lines.push_back( text );
		}
		if( InfoPanelLinesUsed + (int)lines.size() > bodyLines && ! useLetters ) continue;
		for( const std::string& line : lines ) if( InfoPanelLinesUsed < bodyLines ) InfoPanel_AddLine( line.c_str(), true );
		break;
	}
}
