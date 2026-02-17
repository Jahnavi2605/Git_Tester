/****************************************************************************/
// Copyright (c) 2013 Renesas Electronics Corporation. All rights reserved.
//
//
// FILE          : gl3ext_REL.h
// DESCRIPTION   : Renesas extensions header file
// CREATED       : 2013.12.19
// MODIFIED      : -
// AUTHOR        : Renesas Electronics Corporation
// TARGET DEVICE : R-CarH2
// TARGET OS     : INTEGRITY
// HISTORY       :
//                 2013.12.19
//                 - Created release code from RTM0RC7790GLSG0001SWC6C
//                   (Renesas proprietary part only).
/****************************************************************************/

#ifndef __gl3ext_REL_h_
#define __gl3ext_REL_h_

#ifdef __cplusplus
extern "C" {
#endif

#ifndef GL_APIENTRYP
#   define GL_APIENTRYP GL_APIENTRY*
#endif

/*------------------------------------------------------------------------*
 * REL extension tokens
 *------------------------------------------------------------------------*/

/* GL_REL_texture_format_ARGB1555 */
#ifndef GL_REL_texture_format_ARGB1555
#define GL_ARGB_REL                         0x7100
#define GL_UNSIGNED_SHORT_1_5_5_5_REL       0x7101
#endif

/*------------------------------------------------------------------------*
 * End of extension tokens, start of corresponding extension functions
 *------------------------------------------------------------------------*/

/*------------------------------------------------------------------------*
 * REL extension functions
 *------------------------------------------------------------------------*/

/* GL_REL_texture_format_ARGB1555 */
#ifndef GL_REL_texture_format_ARGB1555
#define GL_REL_texture_format_ARGB1555 1
#endif

#ifdef __cplusplus
}
#endif

#endif /* __gl3ext_REL_h_ */
