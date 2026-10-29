/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0046d294 FUN_0046d294
 * Signature and identifiers may be inferred. Body: 0046d294-0046d31a
 * Decompiler message: 
 */

void FUN_0046d294(int *param_1,int *param_2,undefined *param_3)

{
  undefined1 *puVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined1 uVar3;
  undefined4 uStack_24;
  undefined1 *puStack_20;
  undefined1 *puStack_1c;
  char *local_c;
  uint *local_8;
  
  puStack_1c = &stack0xfffffffc;
  local_8 = (uint *)0x0;
  local_c = (char *)0x0;
  puStack_20 = &LAB_0046d31b;
  uStack_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_24;
  uVar3 = *param_2 == 0;
  puVar1 = &stack0xfffffffc;
  if ((bool)uVar3) {
    piVar2 = FUN_0041bf34((int *)&PTR_FUN_00416038,'\x01',param_3);
    *param_2 = (int)piVar2;
    puVar1 = puStack_1c;
  }
  puStack_1c = puVar1;
  FUN_004085b8(param_3,(int *)&local_c);
  FUN_0047098c(local_c,(int *)&local_8);
  FUN_00403e78(local_8,(uint *)&DAT_0046d334);
  if ((bool)uVar3) {
    FUN_0044e604((uint *)"No GIF support!");
  }
  else {
    FUN_004703d0(param_1,param_2,param_3);
  }
  *in_FS_OFFSET = uStack_24;
  puStack_1c = &LAB_0046d322;
  puStack_20 = (undefined1 *)0x46d31a;
  FUN_00403b0c((int *)&local_c,2);
  return;
}

