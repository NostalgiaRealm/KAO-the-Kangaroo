/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004511e4 FUN_004511e4
 * Signature and identifiers may be inferred. Body: 004511e4-0045124f
 * Decompiler message: 
 */

void FUN_004511e4(int *param_1)

{
  int *piVar1;
  int extraout_ECX;
  undefined4 extraout_EDX;
  
  piVar1 = param_1;
  if (*(char *)((int)param_1 + 0x209) == '\x03') {
    for (; (piVar1 != (int *)0x0 && (piVar1[0x54] == 0)); piVar1 = (int *)piVar1[9]) {
    }
    if (piVar1 == (int *)0x0) {
      FUN_00426ba4(param_1);
      return;
    }
    FUN_0044a860(*(int *)PTR_DAT_0047cc8c,piVar1[0x54]);
  }
  else if (*(char *)((int)param_1 + 0x209) == '\x06') {
    piVar1 = FUN_00441ec4(param_1);
    if (piVar1 == (int *)0x0) {
      FUN_00426ba4(param_1);
      return;
    }
    FUN_00447120(piVar1,extraout_EDX,extraout_ECX);
  }
  else {
    FUN_00426ba4(param_1);
  }
  return;
}

