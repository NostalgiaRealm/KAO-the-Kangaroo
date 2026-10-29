/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004660e0 FUN_004660e0
 * Signature and identifiers may be inferred. Body: 004660e0-00466148
 * Decompiler message: 
 */

void FUN_004660e0(int param_1)

{
  undefined4 *puVar1;
  int iVar2;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,0,0x60);
  iVar2 = 0;
  *(undefined4 **)(param_1 + 0x1aa) = puVar1;
  *puVar1 = FUN_004660b0;
  puVar1[1] = FUN_00465c2c;
  puVar1[2] = FUN_00465f24;
  puVar1[3] = FUN_004659e8;
  do {
    *(code **)(*(int *)(param_1 + 0x1aa) + 0x10 + iVar2 * 4) = FUN_004659e8;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  iVar2 = *(int *)(param_1 + 0x1aa);
  *(code **)(iVar2 + 0x10) = FUN_00464d68;
  *(code **)(iVar2 + 0x48) = FUN_00464fec;
  FUN_004660b0(param_1);
  return;
}

