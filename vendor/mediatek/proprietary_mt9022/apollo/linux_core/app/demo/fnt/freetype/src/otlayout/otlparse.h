/*----------------------------------------------------------------------------
 * No Warranty :  Except  as  may  be  otherwise  agreed  to  in  writing, no *
 * warranties  of  any  kind,  whether  express or  implied, are given by MTK *
 * with  respect  to  any  Confidential  Information  or any use thereof, and *
 * the  Confidential  Information  is  provided  on  an  "AS IS"  basis.  MTK *
 * hereby  expressly  disclaims  all  such  warranties, including any implied *
 * warranties   of  merchantability ,  non-infringement  and  fitness  for  a *
 * particular purpose and any warranties arising out of course of performance *
 * course  of dealing or usage of trade.  Parties further acknowledge that in *
 * connection  with  the Purpose, Company may, either presently and/or in the *
 * future,   instruct   MTK   to   assist  it  in  the  development  and  the *
 * implementation,  in accordance with Company's designs, of certain software *
 * relating  to  Company's  product(s)  (the  "Services").   Except as may be *
 * otherwise agreed to in writing, no warranties of any kind, whether express *
 * or  implied,  are  given by MTK with respect to the Services provided, and *
 * the  Services  are  provided  on  an  "AS  IS"  basis.   Company   further *
 * acknowledges  that  the  Services  may  contain  errors,  which testing is *
 * important  and  it  is  solely  responsible for fully testing the Services *
 * and/or   derivatives   thereof   before  they  are  used,  sublicensed  or *
 * distributed.   Should  there  be any third party action brought again MTK, *
 * arising  out  of  or  relating  to  the  Services,  Company agree to fully *
 * indemnify and hold MTK harmless.                                           *
 *---------------------------------------------------------------------------*/
#ifndef __OTL_PARSER_H__
#define __OTL_PARSER_H__

#include "otlayout.h"
#include "otlgdef.h"
#include "otlgsub.h"
#include "otlgpos.h"

OTL_BEGIN_HEADER

  typedef struct OTL_ParserRec_*   OTL_Parser;

  typedef struct OTL_StringRec_*   OTL_String;

  typedef struct OTL_StringGlyphRec_
  {
    OTL_UInt  gindex;
    OTL_UInt  properties;
    OTL_UInt  lig_component;
    OTL_UInt  lig_id;

  } OTL_StringGlyphRec, *OTL_StringGlyph;

  typedef struct OTL_StringRec_
  {
    OTL_StringGlyph  glyphs;
    OTL_UInt         cursor;
    OTL_UInt         length;
    OTL_UInt         capacity;

  } OTL_StringRec;

  typedef struct OTL_ParserRec_
  {
    OTL_Bytes      tab_gdef;
    OTL_Bytes      tab_gsub;
    OTL_Bytes      tab_gpos;
    OTL_Bytes      tab_base;
    OTL_Bytes      tab_jstf;

    OTL_Alternate  alternate;  /* external alternate handler */

    OTL_UInt       context_len;
    OTL_UInt       markup_flags;

    OTL_jmp_buf    jump_buffer;
    OTL_Memory     memory;
    OTL_Error      error;

    OTL_StringRec  strings[2];
    OTL_String     str_in;
    OTL_String     str_out;

  } OTL_ParserRec;

  typedef enum
  {
    OTL_Err_Parser_Ok = 0,
    OTL_Err_Parser_InvalidData,
    OTL_Err_Parser_UncoveredGlyph

  } OTL_ParseError;

  OTL_LOCAL( OTL_UInt )
  otl_parser_get_gindex( OTL_Parser  parser );


  OTL_LOCAL( void )
  otl_parser_error( OTL_Parser  parser, OTL_ParserError  error );

#define  OTL_PARSER_UNCOVERED(x)  \
           otl_parser_error( x, OTL_Err_Parser_UncoveredGlyph )

  OTL_LOCAL( void )
  otl_parser_check_property( OTL_Parser  parser,
                             OTL_UInt    gindex,
                             OTL_UInt    flags,
                             OTL_UInt   *aproperty );

 /* copy current input glyph to output */
  OTL_LOCAL( void )
  otl_parser_copy_1( OTL_Parser  parser );

 /* copy current input glyph to output, replacing its index */
  OTL_LOCAL( void )
  otl_parser_replace_1( OTL_Parser  parser,
                        OTL_UInt    gindex );

 /* copy current input glyph to output, replacing it by several indices */
 /* read directly from the table                                        */
  OTL_LOCAL( void )
  otl_parser_replace_n( OTL_Parser  parser,
                        OTL_UInt    count,
                        OTL_Bytes   indices );

OTL_END_HEADER

#endif /* __OTL_PARSER_H__ */

