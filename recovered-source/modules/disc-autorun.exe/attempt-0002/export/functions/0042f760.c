/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042f760 FUN_0042f760
 * Signature and identifiers may be inferred. Body: 0042f760-0042f7b3
 * Decompiler message: 
 */

void FUN_0042f760(int *param_1)

{
  int iVar1;
  int *piVar2;
  
  iVar1 = FUN_0042c230((int)param_1);
  if (iVar1 < 1) {
    iVar1 = FUN_0040892c("");
    param_1[0x15] = iVar1;
  }
  else {
    piVar2 = FUN_0040890c(iVar1 + 1);
    param_1[0x15] = (int)piVar2;
    iVar1 = FUN_00408920((int)piVar2);
    FUN_0042c240((int)param_1,piVar2,iVar1);
  }
  FUN_0042ae9c();
  (**(code **)(*param_1 + 0x9c))();
  return;
}

