/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004080c8 FUN_004080c8
 * Signature and identifiers may be inferred. Body: 004080c8-004081c4
 * Decompiler message: 
 */

void FUN_004080c8(int *param_1,char param_2,int *param_3)

{
  char *pcVar1;
  int iVar2;
  undefined4 *puVar3;
  int iVar4;
  byte *pbVar5;
  
  FUN_00403ae8(param_3);
  if ((*param_1 != 0) && (param_2 == *(char *)*param_1)) {
    *param_1 = *param_1 + 1;
    iVar4 = 1;
    pbVar5 = (byte *)*param_1;
    pcVar1 = FUN_0040bcb0((byte *)*param_1,param_2);
    *param_1 = (int)pcVar1;
    while ((*param_1 != 0 && (*param_1 = *param_1 + 1, param_2 == *(char *)*param_1))) {
      *param_1 = *param_1 + 1;
      iVar4 = iVar4 + 1;
      pcVar1 = FUN_0040bcb0((byte *)*param_1,param_2);
      *param_1 = (int)pcVar1;
    }
    if (*param_1 == 0) {
      pcVar1 = FUN_004086dc((char *)pbVar5);
      *param_1 = (int)pcVar1;
    }
    iVar2 = *param_1 - (int)pbVar5;
    if (1 < iVar2) {
      if (iVar4 == 1) {
        FUN_00403bd0(param_3,(undefined4 *)pbVar5,iVar2 - 1);
      }
      else {
        FUN_0040409c(param_3,iVar2 - iVar4);
        puVar3 = (undefined4 *)FUN_00403f2c((undefined *)*param_3);
        pcVar1 = FUN_0040bcb0(pbVar5,param_2);
        *param_1 = (int)pcVar1;
        while ((*param_1 != 0 && (*param_1 = *param_1 + 1, param_2 == *(char *)*param_1))) {
          FUN_00402844((undefined4 *)pbVar5,puVar3,*param_1 - (int)pbVar5);
          puVar3 = (undefined4 *)((int)puVar3 + (*param_1 - (int)pbVar5));
          *param_1 = *param_1 + 1;
          pbVar5 = (byte *)*param_1;
          pcVar1 = FUN_0040bcb0((byte *)*param_1,param_2);
          *param_1 = (int)pcVar1;
        }
        if (*param_1 == 0) {
          pcVar1 = FUN_004086dc((char *)pbVar5);
          *param_1 = (int)pcVar1;
        }
        FUN_00402844((undefined4 *)pbVar5,puVar3,(*param_1 - (int)pbVar5) - 1);
      }
    }
  }
  return;
}

