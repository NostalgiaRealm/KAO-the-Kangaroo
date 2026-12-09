/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401942 thunk_FUN_0043b950
 * Signature and identifiers may be inferred. Body: 00401942-00401946
 * Decompiler message: 
 */

uint thunk_FUN_0043b950(char *param_1,undefined4 param_2)

{
  int iVar1;
  undefined *puVar2;
  uint uVar3;
  undefined1 auStack_c00 [1024];
  undefined1 auStack_800 [1024];
  undefined1 auStack_400 [1024];
  
  uVar3 = 0;
  if (DAT_0053eb7c != 0) {
    puVar2 = &DAT_00528dac;
    do {
      iVar1 = FUN_004c0fb0(param_1,puVar2,0x20);
      if (iVar1 == 0) {
        return uVar3;
      }
      uVar3 = uVar3 + 1;
      puVar2 = puVar2 + 0xf4;
    } while (uVar3 < DAT_0053eb7c);
  }
  if (0x27 < DAT_0053eb7c) {
    thunk_FUN_0042ec60(s_Too_many_characters__004d0be8);
  }
  FUN_004b364e(auStack_c00,s_charact__s_output_bin_004d0bcc,param_1);
  FUN_004b364e(auStack_800,s_charact__s_texture_004d0bb4,param_1);
  FUN_004b364e(auStack_400,s_charact__s_sound_def_004d0b98,param_1);
  iVar1 = DAT_0053eb7c * 0xf4;
  thunk_FUN_0040fb60(&DAT_00528cd8 + iVar1,auStack_c00,auStack_800,param_2);
  thunk_FUN_0045a660(&DAT_00528d98 + iVar1,&DAT_00528cd8 + iVar1,s_charact__004d0b8c,auStack_400);
  thunk_FUN_0045a960(&DAT_00528d98 + iVar1);
  _strncpy(&DAT_00528dac + iVar1,param_1,0x20);
  uVar3 = DAT_0053eb7c;
  DAT_0053eb7c = DAT_0053eb7c + 1;
  return uVar3;
}

