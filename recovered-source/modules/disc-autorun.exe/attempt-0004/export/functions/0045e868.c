/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045e868 FUN_0045e868
 * Signature and identifiers may be inferred. Body: 0045e868-0045e8e4
 * Decompiler message: 
 */

void FUN_0045e868(int param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  puVar1 = (undefined4 *)(*(code *)**(undefined4 **)(param_1 + 4))(param_1,1,0x30);
  *(undefined4 **)(param_1 + 0x1b6) = puVar1;
  *puVar1 = &LAB_0045e3b4;
  puVar1[2] = 0;
  puVar1[10] = *(int *)(param_1 + 0x6c) * *(int *)(param_1 + 0x74);
  if (*(int *)(param_1 + 0x12a) == 2) {
    puVar1[1] = FUN_0045e3c8;
    puVar1[3] = FUN_0045e630;
    uVar2 = (**(code **)(*(int *)(param_1 + 4) + 4))(param_1,1,puVar1[10]);
    puVar1[8] = uVar2;
  }
  else {
    puVar1[1] = &LAB_0045e480;
    puVar1[3] = FUN_0045e4b8;
    puVar1[8] = 0;
  }
  FUN_0045e2fc(param_1);
  return;
}

