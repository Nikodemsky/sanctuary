#pragma once

// (Sanctuary) ScreenShotPng.cpp: PNG screenshots of the finished picture. false = nothing will be saved.

struct IDirect3DDevice9;

enum PngShotPixels { PNGSHOT_X8R8G8B8, PNGSHOT_R5G6B5, PNGSHOT_X1R5G5B5 };

bool PngShot_FromBackBuffer( IDirect3DDevice9* dev, const char* fileName );
bool PngShot_FromMemory( const void* src, int pitch, int width, int height, PngShotPixels pixels, const char* fileName );
