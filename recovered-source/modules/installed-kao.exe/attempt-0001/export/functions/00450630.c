/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00450630 FUN_00450630
 * Signature and identifiers may be inferred. Body: 00450630-00450699
 * Decompiler message: 
 */

undefined4 FUN_00450630(int param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  int iVar1;
  
  if (param_2 == 0) {
    return param_4;
  }
  iVar1 = FUN_00450100(param_1,param_2,8,param_3);
  thunk_FUN_0042ebd0(s_id__i_cont__i_defval__i_time__i_004d4ca8,iVar1,param_5,param_4,param_3);
  if (iVar1 < 0) {
    return param_4;
  }
  if ((param_5 != 0) || (*(int *)(param_1 + iVar1 * 8) == param_3)) {
    param_4 = *(undefined4 *)(param_1 + 4 + iVar1 * 8);
  }
  return param_4;
}

