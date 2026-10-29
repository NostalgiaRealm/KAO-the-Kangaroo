/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 100011bd thunk_FUN_10002780
 * Signature and identifiers may be inferred. Body: 100011bd-100011c1
 * Decompiler message: 
 */

void __cdecl thunk_FUN_10002780(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint unaff_EBX;
  uint *puVar6;
  uint unaff_ESI;
  uint *puVar7;
  uint unaff_EDI;
  uint *puVar8;
  uint auStack_d4 [5];
  int iStack_c0;
  undefined4 uStack_bc;
  undefined4 uStack_b8;
  uint auStack_b4 [26];
  uint auStack_4c [4];
  uint uStack_3c;
  uint uStack_38;
  uint uStack_34;
  uint uStack_14;
  
  uStack_bc = 0x140;
  uStack_b8 = 0x140;
  auStack_b4[1] = 0x280;
  auStack_b4[2] = 0x280;
  auStack_b4[0] = 0x200;
  auStack_b4[3] = 800;
  auStack_b4[4] = 0x400;
  auStack_b4[5] = 0x500;
  auStack_b4[6] = 200;
  auStack_b4[7] = 0xf0;
  auStack_b4[8] = 0x180;
  auStack_b4[9] = 400;
  auStack_b4[10] = 0x1e0;
  auStack_b4[0xb] = 600;
  auStack_b4[0xc] = 0x300;
  auStack_b4[0xd] = 0x400;
  iStack_c0 = GetSystemMetrics(0);
  auStack_d4[3] = GetSystemMetrics(1);
  if (*(int *)(param_1 + 0xa0) == 0) {
    *(undefined4 *)(param_1 + 0x2f8c) = 0;
  }
  if (*(int *)(param_1 + 0x2f8c) != 0) {
    if (DAT_100bed3c != (int *)0x0) {
      (**(code **)(*DAT_100bed3c + 8))(DAT_100bed3c);
      DAT_100bed3c = (int *)0x0;
    }
    puVar6 = auStack_b4 + 0xe;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    auStack_b4[0xe] = 0x7c;
    auStack_b4[0xf] = 1;
    uStack_14 = DAT_10025e0c | 0x2200;
    iVar5 = (**(code **)(*DAT_100bed34 + 0x18))(DAT_100bed34,auStack_b4 + 0xe,&DAT_100bed3c,0);
    if (iVar5 != 0) {
      *(undefined4 *)(param_1 + 0x2f8c) = 0;
      return;
    }
    puVar6 = auStack_b4 + 10;
    for (iVar5 = 0x1f; iVar5 != 0; iVar5 = iVar5 + -1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    auStack_b4[10] = 0x7c;
    (**(code **)(*DAT_100bed3c + 0x58))(DAT_100bed3c,auStack_b4 + 10);
    if (((auStack_4c[3] == 0x10) || (auStack_4c[3] == 0x18)) || (auStack_4c[3] == 0x20)) {
      unaff_EDI = *(uint *)(param_1 + 0xa0);
    }
    if (unaff_EDI < unaff_EDI + 8) {
      iVar5 = unaff_EDI * 4;
      puVar6 = (uint *)(unaff_EDI * 0x50 + 0xb4 + param_1);
      uVar4 = unaff_EDI;
      do {
        iVar3 = iVar5 + unaff_EDI * -4;
        uVar1 = *(uint *)((int)auStack_d4 + iVar3);
        if ((unaff_EBX <= uVar1) || (uVar2 = *(uint *)((int)auStack_b4 + iVar3), unaff_ESI <= uVar2)
           ) break;
        puVar6[-2] = uVar1;
        *puVar6 = uVar2;
        puVar6[0x10] = 1;
        puVar6[1] = auStack_4c[3];
        puVar6[-1] = auStack_b4[0xc];
        puVar7 = auStack_4c;
        puVar8 = puVar6 + 8;
        for (iVar3 = 8; iVar3 != 0; iVar3 = iVar3 + -1) {
          *puVar8 = *puVar7;
          puVar7 = puVar7 + 1;
          puVar8 = puVar8 + 1;
        }
        thunk_FUN_10003320(uStack_3c,(int *)(puVar6 + 2),(int *)(puVar6 + 5));
        thunk_FUN_10003320(uStack_38,(int *)(puVar6 + 3),(int *)(puVar6 + 6));
        thunk_FUN_10003320(uStack_34,(int *)(puVar6 + 4),(int *)(puVar6 + 7));
        iVar5 = iVar5 + 4;
        *(int *)(param_1 + 0xa0) = *(int *)(param_1 + 0xa0) + 1;
        uVar4 = uVar4 + 1;
        puVar6 = puVar6 + 0x14;
      } while (uVar4 < unaff_EDI + 8);
    }
    if (DAT_100bed3c != (int *)0x0) {
      (**(code **)(*DAT_100bed3c + 8))(DAT_100bed3c);
      DAT_100bed3c = (int *)0x0;
    }
  }
  return;
}

