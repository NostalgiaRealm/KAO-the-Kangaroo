/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004550d0 FUN_004550d0
 * Signature and identifiers may be inferred. Body: 004550d0-004551bf
 * Decompiler message: 
 */

void FUN_004550d0(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  uint uVar3;
  char local_1c [4];
  uint local_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  uint uStack_4;
  
  thunk_FUN_0049a830(local_1c,8,param_1,0x19f,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  iVar2 = _strncmp(local_1c,&DAT_004d5a48,4);
  if (iVar2 != 0) {
    thunk_FUN_0042ec60(s_LoadBonuses__invalid_magic_004d5a24);
  }
  DAT_0063578c = local_18;
  DAT_00635790 = thunk_FUN_0049a540(local_18 * 0x30,0x1a3,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  uVar3 = 0;
  if (DAT_0063578c != 0) {
    iVar2 = 0;
    do {
      puVar1 = (undefined4 *)(iVar2 + DAT_00635790);
      thunk_FUN_0049a830(&uStack_14,0x14,param_1,0x1ab,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      if (10 < uStack_4) {
        thunk_FUN_0042ec60(s_unknown_bonus_type___u___004d5a04,uStack_4);
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 0x30;
      *puVar1 = uStack_14;
      puVar1[1] = uStack_10;
      puVar1[2] = uStack_c;
      puVar1[4] = uStack_4;
      puVar1[3] = uStack_8;
      *(undefined1 *)((int)puVar1 + 0x29) = 1;
    } while (uVar3 < DAT_0063578c);
  }
  return;
}

