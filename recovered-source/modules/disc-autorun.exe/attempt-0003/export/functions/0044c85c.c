/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044c85c FUN_0044c85c
 * Signature and identifiers may be inferred. Body: 0044c85c-0044c8f8
 * Decompiler message: 
 */

void FUN_0044c85c(int *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  if ((char)param_1[0x4e] != '\0') {
    (**(code **)(*param_1 + 0x40))(param_1,param_2);
    return;
  }
  if (*(char *)((int)param_1 + 0x139) == '\0') {
    uVar3 = FUN_0041a450(param_1[0x4a]);
    uVar4 = FUN_0041a438(param_1[0x4a]);
    FUN_0040ede8(0,0,uVar4,param_2,uVar3);
  }
  else {
    iVar1 = FUN_0041a450(param_1[0x4a]);
    iVar2 = FUN_0041a450(param_1[0x4a]);
    iVar5 = param_1[0xf] - iVar2 >> 1;
    if (iVar5 < 0) {
      iVar5 = iVar5 + (uint)((param_1[0xf] - iVar2 & 1U) != 0);
    }
    iVar2 = FUN_0041a438(param_1[0x4a]);
    iVar6 = param_1[0xe] - iVar2 >> 1;
    if (iVar6 < 0) {
      iVar6 = iVar6 + (uint)((param_1[0xe] - iVar2 & 1U) != 0);
    }
    iVar2 = FUN_0041a438(param_1[0x4a]);
    FUN_0040ee04(iVar6,iVar5,iVar2,param_2,iVar1);
  }
  return;
}

