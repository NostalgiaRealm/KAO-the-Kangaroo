/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043ccfc FUN_0043ccfc
 * Signature and identifiers may be inferred. Body: 0043ccfc-0043cd52
 * Decompiler message: 
 */

void FUN_0043ccfc(int *param_1,undefined4 param_2,undefined4 param_3,char param_4)

{
  int *piVar1;
  undefined4 uVar2;
  
  if ((param_4 != '\0') && ((param_1[10] != 0 || (param_1[0x18] != 0)))) {
    FUN_0043af14(param_1);
  }
  if ((int *)param_1[0x16] == (int *)0x0) {
    piVar1 = (int *)param_1[1];
    uVar2 = FUN_00402fbc(piVar1,(int)&PTR_FUN_00439b28);
    if ((char)uVar2 != '\0') {
      FUN_0043e890(piVar1);
    }
  }
  else {
    FUN_0043ccfc((int *)param_1[0x16],param_1,param_3,'\0');
  }
  return;
}

