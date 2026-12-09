/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00456a30 FUN_00456a30
 * Signature and identifiers may be inferred. Body: 00456a30-00456b79
 * Decompiler message: 
 */

void FUN_00456a30(int param_1,int param_2,int param_3,undefined4 param_4,undefined4 param_5)

{
  undefined4 uVar1;
  
  if (param_2 != 0) {
    param_1 = param_1 + 0x28;
    do {
      *(int *)(param_1 + -0x28) = param_3;
      thunk_FUN_0049a830(param_1 + -0x24,0xc,param_5,299,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814
                        );
      thunk_FUN_0049a830((undefined4 *)(param_1 + -0x18),0xc,param_5,0x12d,
                         s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      thunk_FUN_0049a830(param_1,4,param_5,0x12e,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      if (param_3 == 0) {
        *(undefined4 *)(param_1 + 0x44) = 0;
        *(undefined4 *)(param_1 + 4) = 0;
      }
      else if (param_3 == 1) {
        thunk_FUN_0049a830(param_1 + 0x10,0x20,param_5,0x135,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        uVar1 = thunk_FUN_004541e0(param_1 + 8,param_5,param_4);
        *(undefined4 *)(param_1 + 4) = uVar1;
      }
      else if (param_3 == 2) {
        *(undefined4 *)(param_1 + -0xc) = *(undefined4 *)(param_1 + -0x18);
        *(undefined4 *)(param_1 + -8) = *(undefined4 *)(param_1 + -0x14);
        *(undefined4 *)(param_1 + -4) = *(undefined4 *)(param_1 + -0x10);
        thunk_FUN_0049a830(param_1 + 0x5c,4,param_5,0x13b,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        thunk_FUN_0049a830(param_1 + 0x54,4,param_5,0x13c,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        thunk_FUN_0049a830(param_1 + 0x58,4,param_5,0x13d,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
        thunk_FUN_0049a830(param_1 + 0x60,4,param_5,0x13e,
                           s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      }
      else {
        thunk_FUN_0042ec60(s_Invalid_light_type__004d5c58);
      }
      param_1 = param_1 + 0xa0;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

