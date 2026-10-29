/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467440 FUN_00467440
 * Signature and identifiers may be inferred. Body: 00467440-004674e2
 * Decompiler message: 
 */

void FUN_00467440(int *param_1,undefined1 param_2)

{
  undefined4 *puVar1;
  int iVar2;
  
  FUN_0046720c(param_1,param_2);
  FUN_0046722c(param_1,param_1[0xd] * 3 + 8);
  if ((0xffff < param_1[7]) || (0xffff < param_1[6])) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x28;
    *(undefined4 *)(iVar2 + 0x18) = 0xffff;
    (**(code **)*param_1)();
  }
  FUN_004671dc(param_1,(char)param_1[0xc]);
  FUN_0046722c(param_1,param_1[7]);
  FUN_0046722c(param_1,param_1[6]);
  FUN_004671dc(param_1,(char)param_1[0xd]);
  puVar1 = (undefined4 *)param_1[0xf];
  for (iVar2 = 0; iVar2 < param_1[0xd]; iVar2 = iVar2 + 1) {
    FUN_004671dc(param_1,(char)*puVar1);
    FUN_004671dc(param_1,(char)(puVar1[2] << 4) + (char)puVar1[3]);
    FUN_004671dc(param_1,(char)puVar1[4]);
    puVar1 = puVar1 + 0x15;
  }
  return;
}

