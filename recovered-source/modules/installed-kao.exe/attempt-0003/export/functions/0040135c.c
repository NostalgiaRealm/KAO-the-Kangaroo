/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040135c thunk_FUN_0043c630
 * Signature and identifiers may be inferred. Body: 0040135c-00401360
 * Decompiler message: 
 */

void thunk_FUN_0043c630(int param_1,undefined4 param_2,int param_3,undefined4 param_4,
                       undefined4 param_5,undefined4 param_6)

{
  undefined2 *puVar1;
  undefined2 uStack_8;
  undefined2 uStack_6;
  undefined2 uStack_4;
  
  puVar1 = (undefined2 *)
           ((*(int *)(&DAT_00528ce0 + param_1 * 0xf4) + param_3) * 0x10 +
           *(int *)(&DAT_00528cf4 + param_1 * 0xf4));
  uStack_8 = *puVar1;
  uStack_6 = puVar1[2];
  uStack_4 = puVar1[4];
  thunk_FUN_00416440(&DAT_00528cd8 + param_1 * 0xf4,param_2,&uStack_8,3,param_4,param_5,param_6);
  return;
}

