/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004322d4 reviewed_launcher_004322d4
 * Signature and identifiers may be inferred. Body: 004322d4-00432310
 * Decompiler message: 
 */

undefined1 reviewed_launcher_004322d4(int *param_1)

{
  undefined1 uVar1;
  char cVar2;
  int *piVar3;
  
  uVar1 = 0;
  piVar3 = FUN_00441ec4(param_1);
  if (piVar3 != (int *)0x0) {
    for (; piVar3 != param_1; param_1 = (int *)param_1[9]) {
      if (*(char *)((int)param_1 + 0x47) == '\0') {
        return 0;
      }
      cVar2 = (**(code **)(*param_1 + 0x4c))();
      if (cVar2 == '\0') {
        return 0;
      }
    }
    uVar1 = 1;
  }
  return uVar1;
}

