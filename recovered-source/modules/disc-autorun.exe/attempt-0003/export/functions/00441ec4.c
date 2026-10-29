/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00441ec4 FUN_00441ec4
 * Signature and identifiers may be inferred. Body: 00441ec4-00441eea
 * Decompiler message: 
 */

int * FUN_00441ec4(int *param_1)

{
  undefined4 uVar1;
  int *piVar2;
  
  do {
    piVar2 = param_1;
    param_1 = (int *)piVar2[9];
  } while ((int *)piVar2[9] != (int *)0x0);
  uVar1 = FUN_00402fbc(piVar2,(int)&PTR_reviewed_launcher_00432eb8_00440564);
  if ((char)uVar1 == '\0') {
    return (int *)0x0;
  }
  return piVar2;
}

