/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00467334 FUN_00467334
 * Signature and identifiers may be inferred. Body: 00467334-0046740e
 * Decompiler message: 
 */

void FUN_00467334(int *param_1,int param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int local_1c;
  byte *pbStack_18;
  byte *pbStack_14;
  
  if (param_3 == 0) {
    pbVar4 = (byte *)param_1[param_2 + 0x14];
    local_1c = param_2;
  }
  else {
    pbVar4 = (byte *)param_1[param_2 + 0x18];
    local_1c = param_2 + 0x10;
  }
  if (pbVar4 == (byte *)0x0) {
    iVar2 = *param_1;
    *(undefined4 *)(iVar2 + 0x14) = 0x31;
    *(int *)(iVar2 + 0x18) = local_1c;
    (**(code **)*param_1)();
  }
  if (*(int *)(pbVar4 + 0x111) == 0) {
    FUN_0046720c(param_1,0xc4);
    iVar3 = 0;
    iVar2 = 1;
    pbVar1 = pbVar4;
    do {
      pbVar1 = pbVar1 + 1;
      iVar2 = iVar2 + 1;
      iVar3 = iVar3 + (uint)*pbVar1;
    } while (iVar2 < 0x11);
    FUN_0046722c(param_1,iVar3 + 0x13);
    FUN_004671dc(param_1,(char)local_1c);
    iVar2 = 1;
    pbStack_18 = pbVar4;
    do {
      pbStack_18 = pbStack_18 + 1;
      FUN_004671dc(param_1,*pbStack_18);
      iVar2 = iVar2 + 1;
    } while (iVar2 < 0x11);
    iVar2 = 0;
    pbStack_14 = pbVar4 + 0x11;
    if (0 < iVar3) {
      do {
        FUN_004671dc(param_1,*pbStack_14);
        iVar2 = iVar2 + 1;
        pbStack_14 = pbStack_14 + 1;
      } while (iVar2 < iVar3);
    }
    pbVar4[0x111] = 1;
    pbVar4[0x112] = 0;
    pbVar4[0x113] = 0;
    pbVar4[0x114] = 0;
  }
  return;
}

