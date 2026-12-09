/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004568f0 FUN_004568f0
 * Signature and identifiers may be inferred. Body: 004568f0-004569ed
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_004568f0(undefined4 param_1,undefined4 param_2)

{
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  undefined4 local_4;
  
  thunk_FUN_0049a830(&local_14,0x14,param_1,0x3b2,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  if (local_14 != DAT_004d5c50) {
    thunk_FUN_0042ec60(s__s__wlight_magic__004d5c38,param_2);
  }
  _DAT_00635780 = local_4;
  DAT_00635768 = local_c;
  DAT_00635770 = local_8;
  DAT_006357a0 = local_c + local_8 + local_10;
  DAT_00635760 = local_10;
  DAT_00635764 = thunk_FUN_0049a540(DAT_006357a0 * 0xa0,0x3c3,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  DAT_0063576c = DAT_00635760 * 0xa0 + DAT_00635764;
  DAT_00635774 = DAT_00635768 * 0xa0 + DAT_0063576c;
  DAT_0063579c = DAT_00635764;
  FUN_00456a30(DAT_00635764,DAT_00635760,0,param_2,param_1);
  FUN_00456a30(DAT_0063576c,DAT_00635768,1,param_2,param_1);
  FUN_00456a30(DAT_00635774,DAT_00635770,2,param_2,param_1);
  return;
}

