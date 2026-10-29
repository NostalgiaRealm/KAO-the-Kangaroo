/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0049be30 reviewed_ilt_target_0049be30
 * Signature and identifiers may be inferred. Body: 0049be30-0049bf6c
 * Decompiler message: 
 */

void reviewed_ilt_target_0049be30(int param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  int iVar4;
  undefined1 *puStack_c40;
  int iStack_c3c;
  undefined2 uStack_c38;
  int iStack_c36;
  undefined4 uStack_c32;
  undefined4 uStack_c2e;
  undefined4 uStack_c2a;
  int iStack_c26;
  int iStack_c22;
  undefined2 uStack_c1e;
  undefined2 uStack_c1c;
  undefined4 uStack_c1a;
  int iStack_c16;
  int iStack_c12;
  int iStack_c0e;
  undefined4 uStack_c0a;
  undefined4 uStack_c06;
  undefined1 auStack_c00 [2];
  undefined1 auStack_bfe [3070];
  
  uVar1 = thunk_FUN_0049af10(param_4,1,0x43,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  iStack_c36 = param_2 * param_3 * 3 + 0x36;
  iStack_c16 = param_2 * param_3 * 3;
  uStack_c0a = 0x1000000;
  uStack_c06 = 0x1000000;
  uStack_c38 = 0x4d42;
  uStack_c32 = 0;
  uStack_c2e = 0x36;
  uStack_c2a = 0x28;
  iStack_c26 = param_2;
  iStack_c22 = param_3;
  uStack_c1e = 1;
  uStack_c1c = 0x18;
  uStack_c1a = 0;
  iStack_c12 = param_3;
  iStack_c0e = param_2;
  thunk_FUN_0049aa00(&uStack_c38,0x36,uVar1,0x55,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  if (-1 < param_3 + -1) {
    puStack_c40 = (undefined1 *)(param_1 + (param_3 + -1) * param_2 * 4);
    iStack_c3c = param_3;
    do {
      if (0 < param_2) {
        puVar2 = auStack_bfe;
        puVar3 = puStack_c40;
        iVar4 = param_2;
        do {
          puVar2[-2] = *puVar3;
          puVar2[-1] = puVar3[1];
          *puVar2 = puVar3[2];
          puVar2 = puVar2 + 3;
          iVar4 = iVar4 + -1;
          puVar3 = puVar3 + 4;
        } while (iVar4 != 0);
      }
      thunk_FUN_0049aa00(auStack_c00,param_2 * 3,uVar1,0x61,
                         s_C__Tate_Tatuator_denis_asrc_save_004deff4);
      puStack_c40 = puStack_c40 + param_2 * -4;
      iStack_c3c = iStack_c3c + -1;
    } while (iStack_c3c != 0);
  }
  thunk_FUN_0049aa80(uVar1,100,s_C__Tate_Tatuator_denis_asrc_save_004deff4);
  return;
}

