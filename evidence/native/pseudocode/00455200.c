// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 00455200

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00455200(undefined4 param_1)

{
  undefined4 *puVar1;
  int iVar2;
  ushort *puVar3;
  int iVar4;
  float *pfVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  uint uStack_8c;
  char local_84 [4];
  uint local_80;
  undefined4 uStack_7c;
  undefined4 uStack_78;
  undefined4 uStack_74;
  undefined4 uStack_70;
  undefined4 auStack_6c [8];
  ushort auStack_4c [8];
  undefined2 uStack_3c;
  undefined1 uStack_3a;
  undefined1 uStack_39;
  undefined1 uStack_38;
  undefined1 uStack_37;
  undefined4 uStack_34;
  undefined4 auStack_30 [8];
  uint uStack_10;
  undefined4 uStack_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  thunk_FUN_0049a830(local_84,8,param_1,0x1bb,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  iVar2 = _strncmp(local_84,&DAT_004d5ae8,4);
  if (iVar2 != 0) {
    thunk_FUN_0042ec60(s_LoadBillboards____invalid_magic_004d5ac0);
  }
  DAT_00635784 = local_80;
  DAT_00635788 = thunk_FUN_0049a540(local_80 * 0x8c,0x1bf,
                                    s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
  iVar2 = 0;
  uStack_8c = 0;
  if (DAT_00635784 != 0) {
    do {
      puVar1 = (undefined4 *)(iVar2 + DAT_00635788);
      thunk_FUN_0049a830(&uStack_7c,0x7c,param_1,0x1d6,s_C__Tate_Tatuator_denis_asrc_mapl_004d5814);
      puVar6 = auStack_6c;
      puVar7 = puVar1 + 4;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar7 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar7 = puVar7 + 1;
      }
      *puVar1 = uStack_7c;
      puVar1[1] = uStack_78;
      puVar1[2] = uStack_74;
      puVar1[3] = uStack_70;
      *(undefined2 *)(puVar1 + 0x14) = uStack_3c;
      *(undefined1 *)((int)puVar1 + 0x52) = uStack_3a;
      *(undefined1 *)((int)puVar1 + 0x53) = uStack_39;
      puVar1[0x15] = uStack_34;
      puVar1[0x20] = uStack_c;
      puVar1[0x21] = uStack_8;
      puVar1[0x22] = uStack_4;
      *(undefined2 *)(puVar1 + 0x14) = uStack_3c;
      *(undefined1 *)((int)puVar1 + 0x7e) = uStack_38;
      *(undefined1 *)((int)puVar1 + 0x7d) = uStack_37;
      puVar6 = auStack_30;
      puVar7 = puVar1 + 0x16;
      for (iVar4 = 8; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar7 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar7 = puVar7 + 1;
      }
      iVar4 = 0;
      if ((int)uStack_10 < 0) {
        puVar1[0x1e] = 0;
      }
      else {
        if (DAT_00635740 <= uStack_10) {
          thunk_FUN_0042ec60(s_LoadBilboards____invalid_link_in_004d5a84,uStack_8c);
        }
        puVar1[0x1e] = uStack_10 * 0x200 + DAT_00635744;
      }
      *(undefined1 *)(puVar1 + 0x1f) = 1;
      puVar1[0x15] = uStack_34;
      if ((*(char *)((int)puVar1 + 0x52) != '\x03') && (*(char *)((int)puVar1 + 0x52) != '\x04')) {
        thunk_FUN_0042ec60(s_LoadBillboards___i__invalid_numv_004d5a50,uStack_8c);
      }
      if (*(char *)((int)puVar1 + 0x52) != '\0') {
        puVar3 = auStack_4c + 1;
        pfVar5 = (float *)(puVar1 + 0xd);
        do {
          iVar4 = iVar4 + 1;
          pfVar5[-1] = (float)puVar3[-1] * _DAT_004c73a4;
          *pfVar5 = (float)*puVar3 * _DAT_004c73a4;
          puVar3 = puVar3 + 2;
          pfVar5 = pfVar5 + 2;
        } while (iVar4 < (int)(uint)*(byte *)((int)puVar1 + 0x52));
      }
      uStack_8c = uStack_8c + 1;
      iVar2 = iVar2 + 0x8c;
    } while (uStack_8c < DAT_00635784);
  }
  return;
}


