/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401b77 thunk_FUN_0043fcf0
 * Signature and identifiers may be inferred. Body: 00401b77-00401b7b
 * Decompiler message: 
 */

undefined4 thunk_FUN_0043fcf0(int param_1,uint param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = param_1 * 0x200 + DAT_00635754;
  if (*(uint *)(iVar2 + 0xf8) != 0) {
    if (((int)param_2 < 0) || (*(uint *)(iVar2 + 0xf8) <= param_2)) {
      thunk_FUN_0042ec60(s_a__s_vPlay__i___i___anim_number_o_004d20ac,iVar2 + 0x98,param_2,param_3);
    }
    if (param_3 < 0) {
      thunk_FUN_0042ec60(s_a__s_vPlay__i___i___frame_number_004d2074,iVar2 + 0x98,param_2,param_3);
    }
    iVar1 = thunk_FUN_00413dd0(*(undefined4 *)(iVar2 + 0x18c),param_2);
    *(uint *)(iVar2 + 0x104) = param_2;
    *(undefined4 *)(iVar2 + 0x10c) = 0;
    *(undefined4 *)(iVar2 + 0x110) = 0;
    *(int *)(iVar2 + 0x100) = param_3 % iVar1;
    return 1;
  }
  return 1;
}

