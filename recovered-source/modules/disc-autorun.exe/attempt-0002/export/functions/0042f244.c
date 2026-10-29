/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f244 FUN_0042f244
 * Signature and identifiers may be inferred. Body: 0042f244-0042f2be
 * Decompiler message: 
 */

void FUN_0042f244(int *param_1,int *param_2)

{
  bool bVar1;
  undefined4 uVar2;
  
  FUN_0042d260((int)param_1,0xb036,param_2,0);
  uVar2 = FUN_00402fbc(param_2,(int)&LAB_00428794);
  if ((char)uVar2 == '\0') {
    bVar1 = FUN_00432690((int)param_1);
    if (bVar1) {
      FUN_0042c6e8((int)param_2,*(char *)((int)param_2 + 0x47),'\0');
    }
  }
  else {
    FUN_0042f0bc(param_2,'\x01');
    FUN_0042f8fc(param_2);
  }
  FUN_0042f128((int)param_1,param_2);
  FUN_0042d260((int)param_1,0xb02c,param_2,0);
  FUN_0042ee8c(param_1);
  return;
}

