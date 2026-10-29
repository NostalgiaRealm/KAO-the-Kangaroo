/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00438adc FUN_00438adc
 * Signature and identifiers may be inferred. Body: 00438adc-00438b47
 * Decompiler message: 
 */

void FUN_00438adc(int param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_1c;
  undefined1 *puStack_18;
  undefined1 *puStack_14;
  undefined4 *local_8;
  
  puStack_14 = &stack0xfffffffc;
  local_8 = (undefined4 *)0x0;
  puStack_18 = &LAB_00438b48;
  uStack_1c = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_1c;
  if (param_2 != (int *)0x0) {
    iVar1 = (**(code **)(*param_2 + 0x20))();
    if (*(int *)(param_1 + 0x24) <= iVar1) {
      iVar1 = (**(code **)(*param_2 + 0x2c))();
      if (*(int *)(param_1 + 0x28) <= iVar1) goto LAB_00438b32;
    }
    FUN_0040545c((undefined4 *)PTR_PTR_0047cae8,(int *)&local_8);
    piVar2 = FUN_0040b074((int *)&DAT_0040e188,'\x01',local_8);
    FUN_0040359c(piVar2);
  }
LAB_00438b32:
  *in_FS_OFFSET = uStack_1c;
  puStack_14 = &LAB_00438b4f;
  puStack_18 = (undefined1 *)0x438b47;
  FUN_00403ae8((int *)&local_8);
  return;
}

