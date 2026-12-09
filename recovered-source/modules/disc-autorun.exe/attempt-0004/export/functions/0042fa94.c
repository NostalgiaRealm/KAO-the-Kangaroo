/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042fa94 FUN_0042fa94
 * Signature and identifiers may be inferred. Body: 0042fa94-0042fad1
 * Decompiler message: 
 */

void FUN_0042fa94(int *param_1)

{
  int *piVar1;
  undefined4 uVar2;
  int *piVar3;
  
  piVar3 = param_1;
  while (piVar1 = (int *)piVar3[9], piVar1 != (int *)0x0) {
    piVar3 = piVar1;
    if ((char)piVar1[0x5a] == '\0') {
      return;
    }
  }
  uVar2 = FUN_00402fbc(piVar3,(int)&PTR_reviewed_launcher_00432eb8_00440564);
  if (((char)uVar2 == '\0') && (piVar3[0x59] == 0)) {
    return;
  }
  FUN_0042f998(param_1);
  return;
}

