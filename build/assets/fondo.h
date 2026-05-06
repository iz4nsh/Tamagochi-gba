
//{{BLOCK(fondo)

//======================================================================
//
//	fondo, 240x160@8, 
//	+ palette 256 entries, not compressed
//	+ 451 tiles (t|f reduced) not compressed
//	+ regular map (flat), not compressed, 30x20 
//	Total size: 512 + 28864 + 1200 = 30576
//
//	Time-stamp: 2026-05-06, 23:50:13
//	Exported by Cearn's GBA Image Transmogrifier, v0.9.2
//	( http://www.coranac.com/projects/#grit )
//
//======================================================================

#ifndef GRIT_FONDO_H
#define GRIT_FONDO_H

#define fondoTilesLen 28864
extern const unsigned int fondoTiles[7216];

#define fondoMapLen 1200
extern const unsigned short fondoMap[600];

#define fondoPalLen 512
extern const unsigned short fondoPal[256];

#endif // GRIT_FONDO_H

//}}BLOCK(fondo)
