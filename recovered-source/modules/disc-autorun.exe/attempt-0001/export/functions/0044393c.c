/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0044393c FUN_0044393c
 * Signature and identifiers may be inferred. Body: 0044393c-00443977
 * Decompiler message: 
 */

void FUN_0044393c(int *param_1)

{
  int *piVar1;
  char cVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  
  FUN_0042df8c(param_1);
  piVar1 = (int *)param_1[0x82];
  if (piVar1 != (int *)0x0) {
    param_1[0x82] = 0;
    cVar2 = FUN_00403020(piVar1,extraout_EDX,extraout_ECX);
    if (cVar2 != '\0') {
      FUN_004458bc(param_1,piVar1,extraout_ECX_00);
    }
  }
  return;
}

