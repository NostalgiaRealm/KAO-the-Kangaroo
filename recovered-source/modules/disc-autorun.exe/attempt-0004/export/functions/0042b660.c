/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b660 reviewed_launcher_0042b660
 * Signature and identifiers may be inferred. Body: 0042b660-0042b687
 * Decompiler message: 
 */

void reviewed_launcher_0042b660(int *param_1,int *param_2)

{
  undefined4 uVar1;
  
  if (param_2 != (int *)param_1[9]) {
    uVar1 = FUN_00402fbc(param_2,(int)&LAB_00428794);
    if ((char)uVar1 != '\0') {
      (**(code **)(*param_1 + 0x60))(param_1,param_2);
    }
  }
  return;
}

