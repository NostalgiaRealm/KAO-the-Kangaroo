/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00442730 reviewed_ilt_target_00442730
 * Signature and identifiers may be inferred. Body: 00442730-0044291a
 * Decompiler message: 
 */

void reviewed_ilt_target_00442730(int *param_1,int param_2,int *param_3)

{
  uint *puVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  int iVar4;
  uint uVar5;
  
  thunk_FUN_0042ebd0(s_dump__s_004d27bc,param_3);
  if (param_2 != 0) {
    param_3 = param_1;
    do {
      puVar1 = (uint *)*param_3;
      thunk_FUN_0042ebd0(0x4d27a4,*puVar1,puVar1[2],puVar1[4]);
      uVar5 = 0;
      if (*puVar1 != 0) {
        iVar4 = 0;
        do {
          puVar3 = (undefined1 *)0x4d27a0;
          pbVar2 = (byte *)(puVar1[1] + iVar4);
          if ((pbVar2[1] & 0x80) == 0) {
            puVar3 = &DAT_00522c90;
          }
          thunk_FUN_0042ebd0(s__s_s_i_____s__i___i__004d2784,puVar3,
                             (&PTR_DAT_004d1408)[(uint)*pbVar2 * 3],*(undefined2 *)(pbVar2 + 2),
                             (&PTR_s_bVisible_004d0d44)[(pbVar2[1] & 0x7f) * 3],
                             *(undefined4 *)(pbVar2 + 4),*(undefined4 *)(pbVar2 + 8));
          if (uVar5 != *puVar1 - 1) {
            thunk_FUN_0042ebd0(0x4d2780);
          }
          uVar5 = uVar5 + 1;
          iVar4 = iVar4 + 0x1c;
        } while (uVar5 < *puVar1);
      }
      thunk_FUN_0042ebd0(0x4d2778);
      uVar5 = 0;
      if (puVar1[2] != 0) {
        iVar4 = 0;
        do {
          pbVar2 = (byte *)(iVar4 + puVar1[3]);
          thunk_FUN_0042ebd0(s__s_i_____s____i___i___004d275c,(&PTR_DAT_004d1408)[(uint)*pbVar2 * 3]
                             ,*(undefined2 *)(pbVar2 + 2),
                             *(undefined4 *)((pbVar2[1] & 0x7f) * 0xc + 0x4d0f94),
                             *(undefined4 *)(pbVar2 + 4),*(undefined4 *)(pbVar2 + 8));
          if (uVar5 != puVar1[2] - 1) {
            thunk_FUN_0042ebd0(0x4d2754);
          }
          uVar5 = uVar5 + 1;
          iVar4 = iVar4 + 0x1c;
        } while (uVar5 < puVar1[2]);
      }
      thunk_FUN_0042ebd0(0x4d274c);
      uVar5 = 0;
      if (puVar1[4] != 0) {
        iVar4 = 0;
        do {
          pbVar2 = (byte *)(puVar1[5] + iVar4);
          thunk_FUN_0042ebd0(s__s____i_____s____i___i___004d272c,
                             (&PTR_DAT_004d1408)[(uint)*pbVar2 * 3],*(undefined2 *)(pbVar2 + 2),
                             *(undefined4 *)((pbVar2[1] & 0x7f) * 0xc + 0x4d0f94),
                             *(undefined4 *)(pbVar2 + 4),*(undefined4 *)(pbVar2 + 8));
          if (uVar5 != puVar1[4] - 1) {
            thunk_FUN_0042ebd0(0x4d2754);
          }
          uVar5 = uVar5 + 1;
          iVar4 = iVar4 + 0x1c;
        } while (uVar5 < puVar1[4]);
      }
      thunk_FUN_0042ebd0(&DAT_004d0584);
      param_3 = param_3 + 1;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

