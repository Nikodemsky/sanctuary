// (Sanctuary) PNG screenshots, config "ScreenshotFormat png".
//
// The GIF ones are made from the 8-bit frame the game draws in memory: 256 colours, and nothing that Direct3D adds
// later (orbs, true-colour icons, transparent map, coloured light, post effects). A PNG is a copy of the finished
// picture: ConvertPaletteSurfaceToTrueColor (dx_utility.cpp) calls PngShot_FromBackBuffer just before Present, or
// PngShot_FromMemory with DDraw on. The file is written by a thread, so the game does not stop for it.
//
// Not a user of stdafx.h (no precompiled header): needs only the Windows headers.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define WINDOWS_IGNORE_PACKING_MISMATCH
#include <windows.h>
#include <objbase.h>
#include <d3d9.h>
#include <wincodec.h>
#include <process.h>
#include <memory>
#include <new>
#include <string>
#include <vector>
#include "ScreenShotPng.h"

#pragma comment( lib, "windowscodecs.lib" ) // only the GUIDs
#pragma comment( lib, "ole32.lib" )

namespace {

	struct Picture {
		int width, height;
		std::vector<unsigned char> bgr; // 24 bits, rows without padding
		std::string fileName;
	};

	const LONG MAX_WAITING = 4; // pictures being written; one more is not taken
	volatile LONG Waiting = 0;

	template<typename T> struct Com { // releases itself
		T* p = nullptr;
		~Com(){ if( p ) p->Release(); }
		T* operator->() const { return p; }
	};

	bool Encode( const Picture& pic, IStream* stream )
	{
		Com<IWICImagingFactory> factory;
		Com<IWICBitmapEncoder> encoder;
		Com<IWICBitmapFrameEncode> frame;
		Com<IPropertyBag2> options;
#ifdef CLSID_WICImagingFactory
		const CLSID& factoryId = CLSID_WICImagingFactory1; // the SDK's plain name may mean the Windows 8 one
#else
		const CLSID& factoryId = CLSID_WICImagingFactory;
#endif
		if( FAILED( CoCreateInstance( factoryId, nullptr, CLSCTX_INPROC_SERVER, __uuidof( IWICImagingFactory ), (void**) &factory.p ) ) ) return false;
		if( FAILED( factory->CreateEncoder( GUID_ContainerFormatPng, nullptr, &encoder.p ) ) ) return false;
		if( FAILED( encoder->Initialize( stream, WICBitmapEncoderNoCache ) ) ) return false;
		if( FAILED( encoder->CreateNewFrame( &frame.p, &options.p ) ) ) return false;
		if( options.p ){
			// Pixel art packs best without the row filters (measured: files 20-40% smaller). Still lossless.
			PROPBAG2 name = {};
			name.pstrName = const_cast<wchar_t*>( L"FilterOption" );
			VARIANT value = {};
			value.vt = VT_UI1;
			value.bVal = WICPngFilterNone;
			options->Write( 1, &name, &value ); // refused = the encoder's own choice
		}
		if( FAILED( frame->Initialize( options.p ) ) ) return false;
		if( FAILED( frame->SetSize( pic.width, pic.height ) ) ) return false;
		WICPixelFormatGUID format = GUID_WICPixelFormat24bppBGR;
		if( FAILED( frame->SetPixelFormat( &format ) ) || ! IsEqualGUID( format, GUID_WICPixelFormat24bppBGR ) ) return false;
		if( FAILED( frame->WritePixels( pic.height, pic.width * 3, (UINT) pic.bgr.size(), const_cast<BYTE*>( pic.bgr.data() ) ) ) ) return false;
		return SUCCEEDED( frame->Commit() ) && SUCCEEDED( encoder->Commit() );
	}

	// Encoded in memory first: closing the game in the middle leaves no half of a file
	void Save( const Picture& pic )
	{
		Com<IStream> stream;
		HGLOBAL memory = nullptr;
		STATSTG stat = {};
		if( FAILED( CreateStreamOnHGlobal( nullptr, TRUE, &stream.p ) ) ) return;
		if( ! Encode( pic, stream.p ) ) return;
		if( FAILED( stream->Stat( &stat, STATFLAG_NONAME ) ) || FAILED( GetHGlobalFromStream( stream.p, &memory ) ) ) return;
		const void* data = GlobalLock( memory );
		if( ! data ) return;
		HANDLE file = CreateFileA( pic.fileName.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr );
		if( file != INVALID_HANDLE_VALUE ){
			DWORD written = 0;
			const bool ok = WriteFile( file, data, stat.cbSize.LowPart, &written, nullptr ) && written == stat.cbSize.LowPart;
			CloseHandle( file );
			if( ! ok ) DeleteFileA( pic.fileName.c_str() );
		}
		GlobalUnlock( memory );
	}

	unsigned __stdcall SaveThread( void* param )
	{
		{
			std::unique_ptr<Picture> pic( (Picture*) param );
			const HRESULT com = CoInitializeEx( nullptr, COINIT_MULTITHREADED );
			try{ Save( *pic ); }catch( const std::bad_alloc& ){}
			if( SUCCEEDED( com ) ) CoUninitialize();
		}
		InterlockedDecrement( &Waiting );
		return 0;
	}

	// 8 bits of a channel out of a 5 or 6 bit one
	unsigned char Widen( unsigned v, int bits ){ return (unsigned char) ( ( v << ( 8 - bits ) ) | ( v >> ( 2 * bits - 8 ) ) ); }

	void ConvertRow( const unsigned char* src, unsigned char* dst, int width, PngShotPixels pixels )
	{
		for( int x = 0; x < width; ++x, dst += 3 ){
			if( pixels == PNGSHOT_X8R8G8B8 ){
				dst[ 0 ] = src[ 4 * x ]; dst[ 1 ] = src[ 4 * x + 1 ]; dst[ 2 ] = src[ 4 * x + 2 ];
			}else{
				const unsigned v = src[ 2 * x ] | src[ 2 * x + 1 ] << 8;
				dst[ 0 ] = Widen( v & 31, 5 );
				if( pixels == PNGSHOT_R5G6B5 ){ dst[ 1 ] = Widen( v >> 5 & 63, 6 ); dst[ 2 ] = Widen( v >> 11 & 31, 5 ); }
				else{                           dst[ 1 ] = Widen( v >> 5 & 31, 5 ); dst[ 2 ] = Widen( v >> 10 & 31, 5 ); }
			}
		}
	}
}

bool PngShot_FromMemory( const void* src, int pitch, int width, int height, PngShotPixels pixels, const char* fileName )
{
	if( ! src || width <= 0 || height <= 0 ) return false;
	if( InterlockedIncrement( &Waiting ) <= MAX_WAITING ){
		try{
			std::unique_ptr<Picture> pic( new Picture );
			pic->width = width;
			pic->height = height;
			pic->fileName = fileName;
			pic->bgr.resize( (size_t) width * height * 3 );
			for( int y = 0; y < height; ++y )
				ConvertRow( (const unsigned char*) src + (ptrdiff_t) y * pitch, &pic->bgr[ (size_t) y * width * 3 ], width, pixels );
			if( HANDLE thread = (HANDLE) _beginthreadex( nullptr, 0, SaveThread, pic.get(), 0, nullptr ) ){
				pic.release(); // the thread's now
				CloseHandle( thread );
				return true;
			}
		}catch( const std::bad_alloc& ){}
	}
	InterlockedDecrement( &Waiting );
	return false;
}

// After EndScene, before Present: Present throws the back buffer away (D3DSWAPEFFECT_DISCARD)
bool PngShot_FromBackBuffer( IDirect3DDevice9* dev, const char* fileName )
{
	if( ! dev ) return false;
	Com<IDirect3DSurface9> back, copy;
	D3DSURFACE_DESC desc;
	if( FAILED( dev->GetBackBuffer( 0, 0, D3DBACKBUFFER_TYPE_MONO, &back.p ) ) || FAILED( back->GetDesc( &desc ) ) ) return false;
	PngShotPixels pixels;
	switch( desc.Format ){
	case D3DFMT_X8R8G8B8: case D3DFMT_A8R8G8B8: pixels = PNGSHOT_X8R8G8B8; break;
	case D3DFMT_R5G6B5:                         pixels = PNGSHOT_R5G6B5; break;
	case D3DFMT_X1R5G5B5: case D3DFMT_A1R5G5B5: pixels = PNGSHOT_X1R5G5B5; break;
	default: return false;
	}
	if( FAILED( dev->CreateOffscreenPlainSurface( desc.Width, desc.Height, desc.Format, D3DPOOL_SYSTEMMEM, &copy.p, nullptr ) ) ) return false;
	if( FAILED( dev->GetRenderTargetData( back.p, copy.p ) ) ) return false;
	D3DLOCKED_RECT rect;
	if( FAILED( copy->LockRect( &rect, nullptr, D3DLOCK_READONLY ) ) ) return false;
	const bool ok = PngShot_FromMemory( rect.pBits, rect.Pitch, (int) desc.Width, (int) desc.Height, pixels, fileName );
	copy->UnlockRect();
	return ok;
}
