/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004557e4 FUN_004557e4
 * Signature and identifiers may be inferred. Body: 004557e4-00455814
 * Decompiler message: 
 */

void FUN_004557e4(int *param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  FUN_0042e6c4(param_1,param_2);
  piVar1 = (int *)param_2[0xb];
  uVar2 = FUN_00402fbc(piVar1,(int)&LAB_00452418);
  if ((char)uVar2 != '\0') {
    FUN_00455840(param_1,piVar1);
  }
  return;
}

