/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00440570 reviewed_ilt_target_00440570
 * Signature and identifiers may be inferred. Body: 00440570-004405ea
 * Decompiler message: 
 */

int reviewed_ilt_target_00440570(char *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 *puVar4;
  
  iVar3 = 0;
  if (0 < DAT_00546db8) {
    puVar4 = &DAT_00545db4;
    do {
      iVar1 = __strcmpi((char *)*puVar4,param_1);
      if (iVar1 == 0) {
        return iVar3;
      }
      iVar3 = iVar3 + 1;
      puVar4 = puVar4 + 1;
    } while (iVar3 < DAT_00546db8);
  }
  if (0x3ff < DAT_00546db8) {
    thunk_FUN_0042ec60(s_FATAL__Too_many_Text_symbols__004d2340);
  }
  uVar2 = thunk_FUN_0049a270(param_1,0x660,s_C__Tate_Tatuator_denis_asrc_even_004d22b8);
  (&DAT_00545db4)[DAT_00546db8] = uVar2;
  iVar3 = DAT_00546db8;
  DAT_00546db8 = DAT_00546db8 + 1;
  return iVar3;
}

