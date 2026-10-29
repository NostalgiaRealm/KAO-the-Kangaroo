/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004023ab thunk_FUN_0043e310
 * Signature and identifiers may be inferred. Body: 004023ab-004023af
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043e310(int param_1,uint param_2,int param_3)

{
  int iVar1;
  
  iVar1 = param_1 * 0xa0 + DAT_0063576c;
  if (((int)param_2 < 0) || (*(uint *)(iVar1 + 0x2c) <= param_2)) {
    thunk_FUN_0042ec60(s_l__s_vPlay__i___i___anim_number_o_004d1c94,iVar1 + 0x38,param_2,param_3);
  }
  if ((param_3 < 0) || (*(int *)(*(int *)(iVar1 + 0x30) + 0x38 + param_2 * 0x7c) <= param_3)) {
    thunk_FUN_0042ec60(s_l__s_vPlay__i___i___frame_number_004d1c5c,iVar1 + 0x38,param_2,param_3);
  }
  *(uint *)(iVar1 + 0x6c) = param_2;
  *(int *)(iVar1 + 100) = param_3;
  *(undefined4 *)(iVar1 + 0x74) = 0;
  *(undefined4 *)(iVar1 + 0x78) = 0;
  return 1;
}

