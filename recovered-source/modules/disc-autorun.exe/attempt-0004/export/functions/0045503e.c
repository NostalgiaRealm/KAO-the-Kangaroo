/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045503e gap_routine_0045503e
 * Signature and identifiers may be inferred. Body: 0045503e-004550ca
 * Decompiler message: 
 */

void gap_routine_0045503e(int param_1,char param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  char extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_18;
  undefined *puStack_14;
  undefined1 *puStack_10;
  undefined4 *puStack_8;
  
  puStack_10 = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_14 = &UNK_004550cb;
  uStack_18 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_18;
  if (param_2 != *(char *)(param_1 + 0x20e)) {
    puVar1 = &stack0xfffffffc;
    if ((param_2 != '\0') && (puVar1 = &stack0xfffffffc, *(char *)(param_1 + 0x20d) != '\0')) {
      FUN_0040545c((undefined4 *)PTR_PTR_0047ca3c,(int *)&puStack_8);
      piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',puStack_8);
      FUN_0040359c(piVar2);
      param_2 = extraout_DL;
      puVar1 = puStack_10;
    }
    puStack_10 = puVar1;
    *(char *)(param_1 + 0x20e) = param_2;
    if ((*(char *)(param_1 + 0x200) == '\0') && ((param_2 == '\x02' || (param_2 == '\x03')))) {
      FUN_00454e00(param_1,'\x01');
    }
    FUN_0042f944(param_1);
  }
  *in_FS_OFFSET = uStack_18;
  puStack_10 = &UNK_004550d2;
  puStack_14 = (undefined *)0x4550ca;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

