/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00419e6c reviewed_launcher_00419e6c
 * Signature and identifiers may be inferred. Body: 00419e6c-00419e9f
 * Decompiler message: 
 */

void reviewed_launcher_00419e6c(int *param_1,int *param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = FUN_00402d8c(param_2);
  uVar2 = FUN_00402fbc((int *)param_1[1],iVar1);
  if ((char)uVar2 != '\0') {
    (**(code **)(*param_2 + 8))(param_2,param_1[1]);
    return;
  }
  FUN_0040ff54(param_1,param_2);
  return;
}

