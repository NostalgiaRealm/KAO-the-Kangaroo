/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402eb9 thunk_FUN_0043da20
 * Signature and identifiers may be inferred. Body: 00402eb9-00402ebd
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043da20(int param_1,uint param_2,int param_3)

{
  int iVar1;
  
  iVar1 = param_1 * 0x200 + DAT_00635744;
  if (((int)param_2 < 0) || (*(uint *)(iVar1 + 0xf8) <= param_2)) {
    thunk_FUN_0042ec60(s_o__s_vPlay__i___i___anim_number_o_004d1c24,iVar1 + 0x98,param_2,param_3);
  }
  if ((param_3 < 0) || (*(int *)(*(int *)(iVar1 + 0xfc) + 0x38 + param_2 * 0x7c) <= param_3)) {
    thunk_FUN_0042ec60(s_o__s_vPlay__i___i___frame_number_004d1bec,iVar1 + 0x98,param_2,param_3);
  }
  *(uint *)(iVar1 + 0x104) = param_2;
  *(int *)(iVar1 + 0x100) = param_3;
  *(undefined4 *)(iVar1 + 0x10c) = 0;
  *(undefined4 *)(iVar1 + 0x110) = 0;
  return 1;
}

