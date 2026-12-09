/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0043a930 reviewed_launcher_0043a930
 * Signature and identifiers may be inferred. Body: 0043a930-0043a94d
 * Decompiler message: 
 */

void reviewed_launcher_0043a930(int *param_1,byte param_2)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_1 + 0x28))();
  if (cVar1 != '\0') {
    FUN_0043c874((int *)param_1[6],param_2);
  }
  return;
}

