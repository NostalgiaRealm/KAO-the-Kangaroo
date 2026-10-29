/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041323c FUN_0041323c
 * Signature and identifiers may be inferred. Body: 0041323c-00413280
 * Decompiler message: 
 */

void FUN_0041323c(int *param_1,undefined4 *param_2,undefined4 param_3)

{
  char cVar1;
  code *pcVar2;
  int local_c;
  int *local_8;
  
  local_8 = param_1;
  pcVar2 = (code *)FUN_0040f2e8(*(int *)*param_2);
  if ((pcVar2 != (code *)0x0) && (cVar1 = (*pcVar2)(param_3,&local_c), cVar1 != '\0')) {
    FUN_0040d770(local_8,param_2,local_c);
    return;
  }
  FUN_0041201c();
  return;
}

