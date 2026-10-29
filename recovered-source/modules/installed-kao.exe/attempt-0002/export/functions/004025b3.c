/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004025b3 thunk_FUN_0043bf80
 * Signature and identifiers may be inferred. Body: 004025b3-004025b7
 * Decompiler message: 
 */

undefined4
thunk_FUN_0043bf80(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 *param_4)

{
  int iVar1;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  
  iVar1 = thunk_FUN_00444d60(param_2,&uStack_1c,1,0x42480000);
  if (iVar1 != 0) {
    *param_4 = uStack_1c;
    param_4[1] = uStack_18;
    param_4[2] = uStack_14;
    param_4[3] = uStack_10;
    return 1;
  }
  return 0;
}

