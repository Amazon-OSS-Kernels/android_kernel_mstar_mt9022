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
#ifndef __OTL_TABLE_H__
#define __OTL_TABLE_H__

#include "otlayout.h"

OTL_BEGIN_HEADER

  typedef struct OTL_TableRec_*    OTL_Table;

  typedef enum
  {
    OTL_TABLE_TYPE_GDEF = 1,
    OTL_TABLE_TYPE_GSUB,
    OTL_TABLE_TYPE_GPOS,
    OTL_TABLE_TYPE_BASE,
    OTL_TABLE_TYPE_JSTF

  } OTL_TableType;


 /* this may become a private structure later */
  typedef struct OTL_TableRec_
  {
    OTL_TableType  type;
    OTL_Bytes      base;
    OTL_Bytes      limit;

    OTL_Tag        script_tag;
    OTL_Tag        lang_tag;

    OTL_UInt       lookup_count;
    OTL_Byte*      lookup_flags;

    OTL_UInt       feature_count;
    OTL_Tag        feature_tags;
    OTL_Byte*      feature_flags;

  } OTL_TableRec;


  OTL_API( OTL_Error )
  otl_table_validate( OTL_Bytes      table,
                      OTL_Size       size,
                      OTL_TableType  type,
                      OTL_Size      *abyte_size );

  OTL_API( void )
  otl_table_init( OTL_Table      table,
                  OTL_TableType  type,
                  OTL_Bytes      base,
                  OTL_Size       size );

  OTL_API( void )
  otl_table_set_script( OTL_Table      table,
                        OTL_ScriptTag  script,
                        OTL_LangTag    language );

OTL_END_HEADER

#endif /* __OTL_TABLE_H__ */
