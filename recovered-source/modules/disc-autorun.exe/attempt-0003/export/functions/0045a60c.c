/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0045a60c reviewed_launcher_0045a60c
 * Signature and identifiers may be inferred. Body: 0045a60c-0045a634
 * Decompiler message: 
 */

void reviewed_launcher_0045a60c(int param_1,int *param_2)

{
  int *piVar1;
  undefined4 uVar2;
  
  func_0x0045a3e4(param_1);
  piVar1 = *(int **)(*(int *)(param_1 + 0x20) + 8);
  uVar2 = FUN_0041139c(piVar1);
  (**(code **)(*param_2 + 8))(param_2,piVar1[1],uVar2);
  return;
}

