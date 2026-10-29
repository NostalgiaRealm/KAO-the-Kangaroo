/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042e400 FUN_0042e400
 * Signature and identifiers may be inferred. Body: 0042e400-0042e4f1
 * Decompiler message: 
 */

void FUN_0042e400(int *param_1,char param_2,int *param_3)

{
  undefined1 *puVar1;
  int *piVar2;
  int *extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined1 extraout_DL;
  undefined4 *in_FS_OFFSET;
  undefined4 uStackY_30;
  undefined1 *puStackY_2c;
  undefined1 *puStackY_28;
  undefined4 in_stack_ffffffdc;
  undefined4 in_stack_ffffffe0;
  undefined4 *local_c;
  undefined1 local_5;
  
  local_c = (undefined4 *)0x0;
  local_5 = 0;
  if (param_2 != '\0') {
    puStackY_28 = (undefined1 *)0x42e419;
    param_1 = (int *)FUN_00403144((int)param_1,param_2,param_3,in_stack_ffffffdc,in_stack_ffffffe0);
    param_3 = extraout_ECX;
    local_5 = extraout_DL;
  }
  puStackY_2c = &LAB_0042e4f2;
  uStackY_30 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStackY_30;
  puStackY_28 = &stack0xfffffffc;
  FUN_0042b4c0(param_1,'\0',param_3);
  puVar1 = FUN_00441be0();
  param_1[0x57] = (int)puVar1;
  piVar2 = FUN_004174cc((int *)&PTR_FUN_00415a64,'\x01',extraout_ECX_00);
  param_1[0x4c] = (int)piVar2;
  FUN_00417678(piVar2,param_1[0x18]);
  *(undefined1 *)(param_1 + 0x58) = 1;
  param_1[0x5c] = -1;
  *(undefined1 *)(param_1 + 0x55) = 3;
  if (*(short *)(PTR_DAT_0047cde8 + 4) == 0x11) {
    FUN_00403ae8(param_1 + 0x56);
  }
  else {
    FUN_004485d8(*(int *)PTR_DAT_0047cdc4,(int *)&local_c,extraout_ECX_01);
    FUN_00403b3c(param_1 + 0x56,local_c);
  }
  *(undefined1 *)(param_1 + 0x5f) = 0;
  *(undefined1 *)((int)param_1 + 0x122) = 0xf;
  *(undefined1 *)((int)param_1 + 0x123) = 2;
  *(undefined1 *)(param_1 + 0x49) = 1;
  param_1[0x4a] = 1;
  *in_FS_OFFSET = uStackY_30;
  puStackY_28 = &LAB_0042e4f9;
  puStackY_2c = (undefined1 *)0x42e4f1;
  FUN_00403ae8((int *)&local_c);
  return;
}

