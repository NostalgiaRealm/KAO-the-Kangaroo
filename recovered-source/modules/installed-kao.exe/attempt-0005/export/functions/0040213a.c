/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040213a thunk_FUN_0045e0e0
 * Signature and identifiers may be inferred. Body: 0040213a-0040213e
 * Decompiler message: 
 */

int thunk_FUN_0045e0e0(char *param_1,undefined4 param_2,int param_3)

{
  char *pcVar1;
  undefined4 uVar2;
  int iVar3;
  
  pcVar1 = param_1;
  iVar3 = FUN_004b50f5(param_1,&param_1,10);
  uVar2 = param_2;
  if (*param_1 != '\0') {
    thunk_FUN_004a4a50(param_2,s_error_parsing_integer_number__004dae28);
  }
  if (iVar3 < param_3) {
    thunk_FUN_004a4a50(uVar2,s_value__s_too_small__min_value____004dadfc,pcVar1,param_3);
  }
  return iVar3;
}

