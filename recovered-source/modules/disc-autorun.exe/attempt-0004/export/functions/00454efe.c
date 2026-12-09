/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00454efe gap_routine_00454efe
 * Signature and identifiers may be inferred. Body: 00454efe-00454f69
 * Decompiler message: 
 */

void gap_routine_00454efe(int param_1,char param_2)

{
  undefined1 *puVar1;
  int *piVar2;
  char extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_14;
  undefined *puStack_10;
  undefined1 *puStack_c;
  undefined4 *puStack_8;
  
  puStack_c = &stack0xfffffffc;
  puStack_8 = (undefined4 *)0x0;
  puStack_10 = &UNK_00454f6a;
  uStack_14 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_14;
  if (param_2 != *(char *)(param_1 + 0x20d)) {
    puVar1 = &stack0xfffffffc;
    if ((param_2 != '\0') && (puVar1 = &stack0xfffffffc, *(char *)(param_1 + 0x20e) != '\0')) {
      FUN_0040545c((undefined4 *)PTR_PTR_0047cc10,(int *)&puStack_8);
      piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',puStack_8);
      param_1 = FUN_0040359c(piVar2);
      param_2 = extraout_DL;
      puVar1 = puStack_c;
    }
    puStack_c = puVar1;
    *(char *)(param_1 + 0x20d) = param_2;
    FUN_0042f944(param_1);
  }
  *in_FS_OFFSET = uStack_14;
  puStack_c = &UNK_00454f71;
  puStack_10 = (undefined *)0x454f69;
  FUN_00403ae8((int *)&puStack_8);
  return;
}

