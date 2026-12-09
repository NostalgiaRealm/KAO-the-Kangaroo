/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00423f4c reviewed_launcher_00423f4c
 * Signature and identifiers may be inferred. Body: 00423f4c-00423fbd
 * Decompiler message: 
 */

void reviewed_launcher_00423f4c(int *param_1,int param_2)

{
  char cVar1;
  undefined2 extraout_var;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  undefined1 *puStack_1c;
  undefined1 *puStack_18;
  int iStack_8;
  
  puStack_18 = &stack0xfffffffc;
  iStack_8 = 0;
  puStack_1c = &LAB_00423fbe;
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  FUN_0042c2bc((int)param_1,&iStack_8);
  cVar1 = FUN_00441e54(CONCAT22(extraout_var,*(undefined2 *)(param_2 + 4)),iStack_8);
  if (cVar1 != '\0') {
    cVar1 = FUN_00403020(param_1,extraout_EDX,extraout_ECX);
    if (cVar1 != '\0') {
      FUN_004328e4(param_1);
      *(undefined4 *)(param_2 + 0xc) = 1;
      goto LAB_00423fa8;
    }
  }
  FUN_004318bc((int)param_1,param_2);
LAB_00423fa8:
  *in_FS_OFFSET = uStack_20;
  puStack_18 = &LAB_00423fc5;
  puStack_1c = (undefined1 *)0x423fbd;
  FUN_00403ae8(&iStack_8);
  return;
}

