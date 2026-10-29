/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f170 FUN_0042f170
 * Signature and identifiers may be inferred. Body: 0042f170-0042f241
 * Decompiler message: 
 */

void FUN_0042f170(int *param_1,int *param_2,undefined4 param_3)

{
  bool bVar1;
  undefined4 uVar2;
  
  FUN_00403020(param_2,param_1,param_3);
  FUN_0042d260((int)param_1,0xb02c,param_2,1);
  FUN_0042f0dc((int)param_1,param_2);
  if ((*(byte *)(param_2 + 0x11) & 8) == 0) {
    FUN_0042d260((int)param_2,0xb009,0,0);
    FUN_0042d260((int)param_2,0xb008,0,0);
    FUN_0042d260((int)param_2,0xb023,0,0);
    FUN_0042d260((int)param_2,0xb03d,0,0);
    uVar2 = FUN_00402fbc(param_2,(int)&LAB_00428794);
    if ((char)uVar2 == '\0') {
      bVar1 = FUN_00432690((int)param_1);
      if (bVar1) {
        (**(code **)(*param_2 + 0x74))();
      }
    }
    else {
      FUN_0042d260((int)param_2,0xb011,0,0);
      FUN_0042fa94(param_1);
    }
    FUN_0042edd0(param_1,param_2);
  }
  FUN_0042d260((int)param_1,0xb036,param_2,1);
  return;
}

