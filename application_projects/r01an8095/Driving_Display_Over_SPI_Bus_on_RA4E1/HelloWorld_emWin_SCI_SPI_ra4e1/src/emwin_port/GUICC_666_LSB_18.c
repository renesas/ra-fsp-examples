/*********************************************************************
*                  (c) SEGGER Microcontroller GmbH                   *
*                        The Embedded Experts                        *
*                           www.segger.com                           *
**********************************************************************

----------------------------------------------------------------------
File        : GUICC_666_LSB_18.c
Purpose     : Color conversion routines
---------------------------END-OF-HEADER------------------------------
*/

#include "GUI_Private.h"

/*********************************************************************
*
*       Static code,
*
*       262144 colors, 00000000 00BBBBBB 00GGGGGG 00RRRRRR
*
**********************************************************************
*/
/*********************************************************************
*
*       _Color2Index_666_LSB_18
*/
static LCD_PIXELINDEX _Color2Index_666_LSB_18(LCD_COLOR Color) {
  U32 r, g, b;

#if (GUI_USE_ARGB)
  b = GUI__aConvert_255_63[(Color >>  0) & 0xFF];
  g = GUI__aConvert_255_63[(Color >>  8) & 0xFF];
  r = GUI__aConvert_255_63[(Color >> 16) & 0xFF];
#else
  r = GUI__aConvert_255_63[(Color >>  0) & 0xFF];
  g = GUI__aConvert_255_63[(Color >>  8) & 0xFF];
  b = GUI__aConvert_255_63[(Color >> 16) & 0xFF];
#endif
  return ((U32)r << 0) | ((U32)g << 8) | ((U32)b << 16);
}

/*********************************************************************
*
*       _Index2Color_666_LSB_18
*/
static LCD_COLOR _Index2Color_666_LSB_18(LCD_PIXELINDEX Index) {
  U32 r, g, b;

  r = GUI__aConvert_63_255[((U32)Index >>  0) & 0x3F];
  g = GUI__aConvert_63_255[((U32)Index >>  8) & 0x3F];
  b = GUI__aConvert_63_255[((U32)Index >> 16) & 0x3F];
#if (GUI_USE_ARGB)
  return (b | (g << 8) | (r << 16)) | 0xFF000000ul;
#else
  return r | (g << 8) | (b << 16);
#endif
}

/*********************************************************************
*
*       _GetIndexMask_666_LSB_18
*/
static LCD_PIXELINDEX _GetIndexMask_666_LSB_18(void) {
  return (LCD_PIXELINDEX)0x003F3F3F;
}

/*********************************************************************
*
*       _Color2IndexBulk
*/
static void _Color2IndexBulk(LCD_COLOR * pColor, void * pIndex, U32 NumItems, U8 SizeOfIndex) {
  U32 r, g, b;
  LCD_COLOR Color;
  U8 * p;
  
  p = (U8 *)pIndex;
  do {
    Color = *pColor++;
#if (GUI_USE_ARGB)
    b = GUI__aConvert_255_63[(Color >>  0) & 0xFF];
    g = GUI__aConvert_255_63[(Color >>  8) & 0xFF];
    r = GUI__aConvert_255_63[(Color >> 16) & 0xFF];
#else
    r = GUI__aConvert_255_63[(Color >>  0) & 0xFF];
    g = GUI__aConvert_255_63[(Color >>  8) & 0xFF];
    b = GUI__aConvert_255_63[(Color >> 16) & 0xFF];
#endif
    *((U32 *)(void *)p) = (r << 0) | (g << 8) | (b << 16);
    p += SizeOfIndex;
  } while (--NumItems);
}

/*********************************************************************
*
*       _Index2ColorBulk
*/
static void _Index2ColorBulk(void * pIndex, LCD_COLOR * pColor, U32 NumItems, U8 SizeOfIndex) {
  U32 r, g, b;
  U32 Index;
  U8 * p;

  p = (U8 *)pIndex;
  do {
    Index = *((U32 *)(void *)p);
    r = GUI__aConvert_63_255[(Index >>  0) & 0x3F];
    g = GUI__aConvert_63_255[(Index >>  8) & 0x3F];
    b = GUI__aConvert_63_255[(Index >> 16) & 0x3F];
#if (GUI_USE_ARGB)
    *pColor++ = (b | (g << 8) | (r << 16)) | 0xFF000000ul;
#else
    *pColor++ = r | (g << 8) | (b << 16);
#endif
    p += SizeOfIndex;
  } while (--NumItems);
}

/*********************************************************************
*
*       Public data
*
**********************************************************************
*/
/*********************************************************************
*
*       LCD_API_ColorConv_666_LSB_18
*
* Purpose
*   API table for this color conversion mode. Only used by memory
*   devices in this mode.
*/
const LCD_API_COLOR_CONV LCD_API_ColorConv_666_LSB_18 = {
  _Color2Index_666_LSB_18,
  _Index2Color_666_LSB_18,
  _GetIndexMask_666_LSB_18,
  1,
  _Color2IndexBulk,
  _Index2ColorBulk
};

/*************************** End of file ****************************/
