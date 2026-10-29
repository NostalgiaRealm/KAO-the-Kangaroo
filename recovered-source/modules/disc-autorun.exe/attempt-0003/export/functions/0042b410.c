/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042b410 reviewed_launcher_0042b410
 * Signature and identifiers may be inferred. Body: 0042b410-0042b42d
 * Decompiler message: 
 */

void reviewed_launcher_0042b410(int *param_1,uint *param_2)

{
  char cVar1;
  
  cVar1 = (**(code **)(*param_1 + 0x20))();
  if (cVar1 != '\0') {
    FUN_0042c2ec(param_1[6],param_2);
  }
  return;
}

