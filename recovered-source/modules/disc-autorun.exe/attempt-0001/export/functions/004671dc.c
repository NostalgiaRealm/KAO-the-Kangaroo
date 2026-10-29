/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004671dc FUN_004671dc
 * Signature and identifiers may be inferred. Body: 004671dc-00467208
 * Decompiler message: 
 */

void FUN_004671dc(int *param_1,undefined1 param_2)

{
  int *piVar1;
  int *piVar2;
  undefined1 *puVar3;
  int iVar4;
  
  piVar2 = (int *)param_1[5];
  puVar3 = (undefined1 *)*piVar2;
  *piVar2 = *piVar2 + 1;
  *puVar3 = param_2;
  piVar1 = piVar2 + 1;
  *piVar1 = *piVar1 + -1;
  if (*piVar1 == 0) {
    iVar4 = (*(code *)piVar2[3])(param_1);
    if (iVar4 == 0) {
      *(undefined4 *)(*param_1 + 0x14) = 0x16;
      (**(code **)*param_1)();
    }
  }
  return;
}

