/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402a54 thunk_FUN_0049a830
 * Signature and identifiers may be inferred. Body: 00402a54-00402a58
 * Decompiler message: 
 */

void thunk_FUN_0049a830(undefined4 param_1,int param_2,undefined4 param_3,undefined4 param_4,
                       undefined4 param_5)

{
  int iVar1;
  
  if (DAT_005cce4c == 0) {
    if (param_2 != 0) {
      iVar1 = FUN_004b53bc(param_1,param_2,1,param_3);
      if (iVar1 == 0) {
        thunk_FUN_0042ec60(s__s__i___File_reading_failure__si_004deca8,param_5,param_4,param_2);
      }
    }
  }
  else if (param_2 != 0) {
    iVar1 = FUN_004b53bc(param_1,param_2,1,param_3);
    if (iVar1 == 0) {
      thunk_FUN_0042ec60(s__s__i___File_reading_failure__si_004deca8,param_5,param_4,param_2);
      return;
    }
  }
  return;
}

