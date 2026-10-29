/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ae5 thunk_FUN_004a47f0
 * Signature and identifiers may be inferred. Body: 00402ae5-00402ae9
 * Decompiler message: 
 */

void thunk_FUN_004a47f0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  
  if (0x3ff < DAT_00627ef0) {
    thunk_FUN_0042ec60(s_TexCache_overflow__004df8d4);
  }
  uVar2 = DAT_00627ef0;
  iVar1 = DAT_00627ef0 * 4;
  DAT_00627ef0 = DAT_00627ef0 + 1;
  uVar3 = thunk_FUN_0049a270(param_1,0x25,s_C__Tate_Tatuator_denis_asrc_TexC_004df8a0);
  (&DAT_00623ef0)[iVar1] = uVar3;
  (&DAT_00623ef4)[uVar2 * 4] = param_3;
  (&DAT_00623efc)[uVar2 * 4] = param_4;
  (&DAT_00623ef8)[uVar2 * 4] = param_2;
  return;
}

