/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045620c reviewed_launcher_0045620c
 * Signature and identifiers may be inferred. Body: 0045620c-00456243
 * Decompiler message: 
 */

void reviewed_launcher_0045620c(int *param_1)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  
  iVar1 = FUN_00454cf4(param_1);
  if (-1 < iVar1) {
    uVar2 = FUN_00454cf4(param_1);
    piVar3 = (int *)(**(code **)(*(int *)param_1[0x84] + 0x18))((int *)param_1[0x84],uVar2);
    FUN_00456124(param_1,piVar3);
    return;
  }
  FUN_00456124(param_1,(int *)0x0);
  return;
}

