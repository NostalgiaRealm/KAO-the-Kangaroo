/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0040892c FUN_0040892c
 * Signature and identifiers may be inferred. Body: 0040892c-00408955
 * Decompiler message: 
 */

undefined4 FUN_0040892c(char *param_1)

{
  int iVar1;
  int *piVar2;
  undefined4 uVar3;
  
  if (param_1 == (char *)0x0) {
    return 0;
  }
  iVar1 = FUN_004086c4(param_1);
  piVar2 = FUN_0040890c(iVar1 + 1U);
  uVar3 = FUN_004086f0(piVar2,(undefined4 *)param_1,iVar1 + 1U);
  return uVar3;
}

