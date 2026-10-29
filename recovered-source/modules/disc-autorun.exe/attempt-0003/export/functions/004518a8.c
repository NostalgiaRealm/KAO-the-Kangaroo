/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004518a8 FUN_004518a8
 * Signature and identifiers may be inferred. Body: 004518a8-0045191c
 * Decompiler message: 
 */

void FUN_004518a8(int *param_1,int *param_2,char param_3)

{
  char cVar1;
  undefined4 uVar2;
  int *piVar3;
  int iVar4;
  undefined4 extraout_ECX;
  
  FUN_00426a50(param_1,param_2,param_3);
  uVar2 = FUN_00402fbc(param_2,(int)&PTR_reviewed_launcher_0043756c_00436db4);
  if ((char)uVar2 != '\0') {
    piVar3 = (int *)FUN_00451568((int)param_1);
    cVar1 = (**(code **)(*piVar3 + 0x1c))();
    if ((((cVar1 != '\0') && (param_2[0x13] != 0)) && (*(int *)(param_2[0x13] + 0x2c) != 0)) &&
       (-1 < param_2[0x19])) {
      iVar4 = FUN_0043824c(*(int **)(param_2[0x13] + 0x2c));
      if (param_2[0x19] < iVar4) {
        FUN_00451818(*(int **)(param_2[0x13] + 0x2c),param_2[0x19],extraout_ECX,
                     (int)&stack0xfffffffc);
      }
    }
  }
  return;
}

