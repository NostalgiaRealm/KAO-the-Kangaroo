/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402e1e thunk_FUN_004429a0
 * Signature and identifiers may be inferred. Body: 00402e1e-00402e22
 * Decompiler message: 
 */

void thunk_FUN_004429a0(undefined4 *param_1,uint param_2)

{
  byte bVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  undefined4 *puVar9;
  undefined1 *puVar10;
  int iVar11;
  uint uStack_4;
  
  DAT_0054c06c = 0;
  uStack_4 = 0;
  uVar7 = DAT_004d2d48;
  if (param_2 != 0) {
    do {
      puVar2 = (uint *)*param_1;
      if (DAT_0054c06c != 0) {
        return;
      }
      if ((puVar2[6] & uVar7) != 0) {
        uVar8 = 0;
        if (*puVar2 != 0) {
          puVar9 = (undefined4 *)(puVar2[1] + 4);
          do {
            uVar5 = (**(code **)(&DAT_004d0d48 + (*(byte *)((int)puVar9 + -3) & 0x7f) * 0xc))
                              (*(undefined2 *)((int)puVar9 + -2),*puVar9,puVar9[1]);
            uVar7 = DAT_004d2d48;
            if (uVar5 == *(byte *)((int)puVar9 + -3) >> 7) break;
            puVar9 = puVar9 + 7;
            uVar8 = uVar8 + 1;
          } while (uVar8 < *puVar2);
        }
        if (uVar8 == *puVar2) {
          uVar8 = puVar2[2];
          puVar10 = (undefined1 *)puVar2[3];
        }
        else {
          uVar8 = puVar2[4];
          puVar10 = (undefined1 *)puVar2[5];
        }
        for (; uVar8 != 0; uVar8 = uVar8 - 1) {
          if ((uVar7 & 1) == 0) {
            if ((uVar7 & 2) == 0) {
              if ((uVar7 & 4) == 0) {
                iVar11 = *(int *)(puVar10 + 0x18);
              }
              else {
                iVar11 = *(int *)(puVar10 + 0x14);
              }
            }
            else {
              iVar11 = *(int *)(puVar10 + 0x10);
            }
          }
          else {
            iVar11 = *(int *)(puVar10 + 0xc);
          }
          if (iVar11 < 1) {
            (**(code **)(&DAT_004d0f98 + ((byte)puVar10[1] & 0x7f) * 0xc))
                      (*(undefined2 *)(puVar10 + 2),*(undefined4 *)(puVar10 + 4),
                       *(undefined4 *)(puVar10 + 8));
          }
          else {
            if (DAT_005495c4 == 0x200) {
              thunk_FUN_0042ec60(s_Too_many_queued_commands__004d27c8);
            }
            iVar4 = DAT_005495c4;
            iVar6 = DAT_005495c4 * 0x10;
            iVar3 = DAT_005495c4 * 4;
            *(undefined1 *)(&DAT_0054a064 + DAT_005495c4 * 4) = *puVar10;
            *(undefined2 *)((int)&DAT_0054a064 + iVar6 + 2) = *(undefined2 *)(puVar10 + 2);
            (&DAT_0054a068)[iVar4 * 4] = *(undefined4 *)(puVar10 + 4);
            bVar1 = *(byte *)((int)&DAT_0054a064 + iVar6 + 1);
            (&DAT_0054a06c)[iVar4 * 4] = *(undefined4 *)(puVar10 + 8);
            *(byte *)((int)&DAT_0054a064 + iVar6 + 1) = (puVar10[1] ^ bVar1) & 0x7f ^ bVar1;
            (&DAT_0054a060)[iVar3] = DAT_00557d3c + iVar11 * 4;
            DAT_005495c4 = DAT_005495c4 + 1;
          }
          puVar10 = puVar10 + 0x1c;
          uVar7 = DAT_004d2d48;
        }
      }
      uStack_4 = uStack_4 + 1;
      param_1 = param_1 + 1;
    } while (uStack_4 < param_2);
  }
  return;
}

