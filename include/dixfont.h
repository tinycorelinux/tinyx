/***********************************************************
Copyright 1987 by Digital Equipment Corporation, Maynard, Massachusetts.

                        All Rights Reserved

Permission to use, copy, modify, and distribute this software and its
documentation for any purpose and without fee is hereby granted,
provided that the above copyright notice appear in all copies and that
both that copyright notice and this permission notice appear in
supporting documentation, and that the name of Digital not be
used in advertising or publicity pertaining to distribution of the
software without specific, written prior permission.

DIGITAL DISCLAIMS ALL WARRANTIES WITH REGARD TO THIS SOFTWARE, INCLUDING
ALL IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS, IN NO EVENT SHALL
DIGITAL BE LIABLE FOR ANY SPECIAL, INDIRECT OR CONSEQUENTIAL DAMAGES OR
ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS
SOFTWARE.

******************************************************************/

#ifndef DIXFONT_H
#define DIXFONT_H 1

#include "dix.h"
#include <X11/fonts/font.h>
#include "closure.h"
#include <X11/fonts/fontstruct.h>
#include <X11/fonts/libxfont2.h>

#define QueryGlyphExtents xfont2_query_glyph_extents
#define QueryTextExtents xfont2_query_text_extents
#define ParseGlyphCachingMode xfont2_parse_glyph_caching_mode
#define InitGlyphCaching xfont2_init_glyph_caching
#define MakeFontPatternCache xfont2_make_font_pattern_cache
#define FreeFontPatternCache xfont2_free_font_pattern_cache
#define EmptyFontPatternCache xfont2_empty_font_pattern_cache
#define CacheFontPattern xfont2_cache_font_pattern
#define FindCachedFontPattern xfont2_find_cached_font_pattern
#define RemoveCachedFontPattern xfont2_remove_cached_font_pattern
#define MakeFontNamesRecord xfont2_make_font_names_record
#define FreeFontNames xfont2_free_font_names
#define AddFontNamesName xfont2_add_font_names_name
#define AllocateFontPrivateIndex xfont2_allocate_font_private_index
#define _FontSetNewPrivate xfont2_font_set_private

#define NullDIXFontProp ((DIXFontPropPtr)0)

typedef struct _DIXFontProp *DIXFontPropPtr;

extern FPEFunctions *fpe_functions;

int FontToXError(int /*err*/);

Bool SetDefaultFont(char * /*defaultfontname*/);

void QueueFontWakeup(FontPathElementPtr /*fpe*/);

void RemoveFontWakeup(FontPathElementPtr /*fpe*/);

void FontWakeup(pointer /*data*/,
		       int /*count*/,
		       pointer /*LastSelectMask*/);

int OpenFont(ClientPtr /*client*/,
		    XID /*fid*/,
		    Mask /*flags*/,
		    unsigned /*lenfname*/,
		    char * /*pfontname*/);

int CloseFont(pointer /*pfont*/,
		     XID /*fid*/);

typedef struct _xQueryFontReply *xQueryFontReplyPtr;

void QueryFont(FontPtr /*pFont*/,
		      xQueryFontReplyPtr /*pReply*/,
		      int /*nProtoCCIStructs*/);

int ListFonts(ClientPtr /*client*/,
		     unsigned char * /*pattern*/,
		     unsigned int /*length*/,
		     unsigned int /*max_names*/);

int
doListFontsWithInfo(ClientPtr /*client*/,
		    LFWIclosurePtr /*c*/);

int doPolyText(ClientPtr /*client*/,
		      PTclosurePtr /*c*/
);

int PolyText(ClientPtr /*client*/,
		    DrawablePtr /*pDraw*/,
		    GCPtr /*pGC*/,
		    unsigned char * /*pElt*/,
		    unsigned char * /*endReq*/,
		    int /*xorg*/,
		    int /*yorg*/,
		    int /*reqType*/,
		    XID /*did*/);

int doImageText(ClientPtr /*client*/,
		       ITclosurePtr /*c*/);

int ImageText(ClientPtr /*client*/,
		     DrawablePtr /*pDraw*/,
		     GCPtr /*pGC*/,
		     int /*nChars*/,
		     unsigned char * /*data*/,
		     int /*xorg*/,
		     int /*yorg*/,
		     int /*reqType*/,
		     XID /*did*/);

int SetFontPath(ClientPtr /*client*/,
		       int /*npaths*/,
		       unsigned char * /*paths*/,
		       int * /*error*/);

int SetDefaultFontPath(char * /*path*/);

unsigned char *GetFontPath(int * /*count*/,
				  int * /*length*/);

int LoadGlyphs(ClientPtr /*client*/,
		      FontPtr /*pfont*/,
		      unsigned /*nchars*/,
		      int /*item_size*/,
		      unsigned char * /*data*/);

void DeleteClientFontStuff(ClientPtr /*client*/);

/* Quartz support on Mac OS X pulls in the QuickDraw
   framework whose InitFonts function conflicts here. */
void InitFonts(void);

void FreeFonts(void);

FontPtr XFONT_LTO find_old_font(XID /*id*/);

void GetGlyphs(FontPtr     /*font*/,
		      unsigned long /*count*/,
		      unsigned char * /*chars*/,
		      FontEncoding /*fontEncoding*/,
		      unsigned long * /*glyphcount*/,
		      CharInfoPtr * /*glyphs*/);

#endif				/* DIXFONT_H */
