/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040198d thunk_FUN_004a0d40
 * Signature and identifiers may be inferred. Body: 0040198d-00401991
 * Decompiler message: 
 */

undefined1 * thunk_FUN_004a0d40(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uVar1 = param_2;
  uStack_4 = 4;
  uStack_8 = 4;
  iVar2 = CallDLL(param_1,param_2,0,&uStack_4,&param_2);
  if (iVar2 != 0) {
    thunk_FUN_0042ebd0(s_Key___s_not_found_004df6d4,uVar1);
    return (undefined1 *)&uStack_8;
  }
  thunk_FUN_0042ebd0(s_Key___s_value___d_004df6bc,uVar1,&uStack_8);
  return (undefined1 *)&uStack_8;
}

