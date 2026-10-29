/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00450324 FUN_00450324
 * Signature and identifiers may be inferred. Body: 00450324-00450380
 * Decompiler message: 
 */

int * FUN_00450324(int param_1,int param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 4) + 8) + -1;
  if (-1 < iVar2) {
    do {
      piVar1 = (int *)FUN_0040f860(*(undefined4 **)(param_1 + 4),iVar2);
      if ((param_2 == piVar1[10]) && (param_3 == piVar1[9])) {
        return piVar1;
      }
      iVar2 = iVar2 + -1;
    } while (iVar2 != -1);
  }
  piVar1 = FUN_0045019c((int *)&PTR_reviewed_launcher_00438a2c_0045007c,'\x01',param_2,param_3);
  FUN_0040f704(*(int **)(param_1 + 4),(int)piVar1);
  return piVar1;
}

