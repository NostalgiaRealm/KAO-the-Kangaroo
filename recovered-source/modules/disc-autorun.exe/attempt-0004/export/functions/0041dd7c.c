/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041dd7c reviewed_launcher_0041dd7c
 * Signature and identifiers may be inferred. Body: 0041dd7c-0041dda4
 * Decompiler message: 
 */

void reviewed_launcher_0041dd7c(int param_1,int *param_2,undefined4 param_3)

{
  int *piVar1;
  int iVar2;
  
  FUN_0041db50(param_1,param_2,param_3);
  piVar1 = *(int **)(*(int *)(param_1 + 0x20) + 0xc);
  iVar2 = FUN_0041139c(piVar1);
  FUN_0041140c(param_2,piVar1[1],iVar2);
  return;
}

