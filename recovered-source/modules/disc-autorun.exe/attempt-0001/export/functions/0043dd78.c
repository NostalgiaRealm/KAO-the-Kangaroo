/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043dd78 FUN_0043dd78
 * Signature and identifiers may be inferred. Body: 0043dd78-0043ddeb
 * Decompiler message: 
 */

undefined4 FUN_0043dd78(int *param_1)

{
  char cVar1;
  int *piVar2;
  undefined4 uVar3;
  
  piVar2 = (int *)FUN_0043dcbc((int)param_1);
  if (piVar2 != (int *)0x0) {
    if ((*(byte *)(piVar2 + 8) & 0x10) == 0) {
      FUN_0043ce20((int)piVar2);
    }
    (**(code **)(*piVar2 + 0x40))();
    cVar1 = FUN_0043d464((int)piVar2,'\0');
    if ((cVar1 != '\0') || (cVar1 = FUN_0043d934((int)piVar2,'\0'), cVar1 != '\0')) {
      FUN_0043af14(piVar2);
    }
    return 1;
  }
  if ((*(byte *)(param_1 + 8) & 0x10) != 0) {
    return 0;
  }
  uVar3 = FUN_00402fbc(param_1,(int)&PTR_FUN_00439e00);
  if ((char)uVar3 == '\0') {
    return 0;
  }
  FUN_0043ce20(param_1[10]);
  return 0;
}

