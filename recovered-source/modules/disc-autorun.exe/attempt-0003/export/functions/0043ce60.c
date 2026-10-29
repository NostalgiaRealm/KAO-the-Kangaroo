/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043ce60 reviewed_launcher_0043ce60
 * Signature and identifiers may be inferred. Body: 0043ce60-0043ceb1
 * Decompiler message: 
 */

void reviewed_launcher_0043ce60(int param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (*(int **)(param_1 + 0x58) != (int *)0x0) {
    FUN_0043cc98(*(int **)(param_1 + 0x58),param_1);
  }
  if (param_2 != (int *)0x0) {
    uVar1 = FUN_00402fbc(param_2,(int)&LAB_00439a34);
    if ((char)uVar1 == '\0') {
      uVar1 = FUN_00402fbc(param_2,(int)&LAB_00439638);
      if ((char)uVar1 != '\0') {
        func_0x0043cc7c(param_2,param_1);
      }
    }
    else {
      func_0x0043cc7c(param_2[10],param_1);
    }
  }
  return;
}

