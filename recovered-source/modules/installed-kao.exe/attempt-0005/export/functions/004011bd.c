/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004011bd thunk_FUN_0043daf0
 * Signature and identifiers may be inferred. Body: 004011bd-004011c1
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043daf0(int param_1,int param_2,int param_3)

{
  thunk_FUN_004ab700(param_1 * 0x200 + DAT_00635744,(float)((param_2 / 1000) % 1000) * 0.01,
                     (float)(param_2 % 1000) * 0.01,(float)((param_3 / 1000) % 1000) * 0.001,
                     (float)(param_3 % 1000) * 0.01,0x400,1);
  return 1;
}

