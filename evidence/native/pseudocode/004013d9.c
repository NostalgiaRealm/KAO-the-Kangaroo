// Binary SHA256 cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
// Ghidra generated pseudocode; noncompilable; not original source. Function 004013d9

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_00470a50(ushort *param_1,int param_2,int param_3,uint param_4,int param_5)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  byte bVar7;
  undefined4 uVar8;
  ushort *puVar9;
  undefined4 *puVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  ushort *puVar16;
  int iStack_8;
  
  iVar6 = param_4;
  if (-1 < param_2 + -1) {
    iStack_8 = param_2;
    do {
      puVar9 = param_1 + 2;
      uVar14 = (uint)(param_1[1] >> 3);
      if (param_1 != (ushort *)0x0) {
        if (DAT_0057d504 == 0) {
          uVar2 = *param_1;
          if ((uVar2 & 0x8000) == 0) {
            iVar12 = DAT_00635728 + (uint)uVar2 * 0x24;
            iVar3 = *(int *)(DAT_00635728 + 0x14 + (uint)uVar2 * 0x24);
            if (-1 < iVar3) {
              thunk_FUN_00494c90(iVar3);
            }
            if ((*(byte *)(iVar12 + 0xe) & 1) == 0) {
              uVar8 = *(undefined4 *)(iVar12 + 0x10);
            }
            else {
              uVar8 = thunk_FUN_00454550(iVar12 + 0x18,DAT_00557d3c >> 2);
            }
            (*DAT_005ccda8)(3,uVar8);
            bVar1 = (byte)param_1[1] >> 1;
            bVar7 = bVar1 & 3;
            if ((bVar1 & 3) == 0) {
              bVar7 = -(param_5 != 0xff) & 2;
            }
            (*DAT_005ccda8)(5,bVar7);
          }
          else {
            (*DAT_005ccda8)(3,0);
            (*DAT_005ccda8)(5,0);
          }
          (*DAT_005ccda8)(4,((byte)~(byte)param_1[1] & 1) << 1 | 1);
        }
        else {
          (*DAT_005ccda8)(3,*param_1);
          bVar1 = (byte)param_1[1] >> 1;
          bVar7 = bVar1 & 3;
          if ((bVar1 & 3) == 0) {
            bVar7 = -(param_5 != 0xff) & 2;
          }
          (*DAT_005ccda8)(5,bVar7);
          (*DAT_005ccda8)(4,2 - (uint)((param_1[1] & 1) != 0));
        }
      }
      for (; param_1 = puVar9, uVar14 != 0; uVar14 = uVar14 - 1) {
        puVar16 = param_1 + 1;
        puVar9 = param_1 + 4;
        uVar13 = *(uint *)((uint)*puVar16 * 0x20 + 0x18 + iVar6);
        uVar11 = (uint)(byte)*param_1;
        uVar15 = uVar13;
        uVar5 = uVar11;
        while (uVar5 = uVar5 - 1, uVar5 != 0) {
          uVar2 = *puVar9;
          puVar9 = puVar9 + 3;
          uVar4 = *(uint *)((uint)uVar2 * 0x20 + 0x18 + iVar6);
          uVar13 = uVar13 | uVar4;
          uVar15 = uVar15 & uVar4;
        }
        if (uVar15 == 0) {
          if ((uVar13 & 0x10) == 0) {
            if ((uVar13 & 0x20) == 0) {
              bVar1 = *(byte *)((int)param_1 + 1);
              if (bVar1 == 0xff) {
                puVar10 = &DAT_0057cd0c;
                uVar13 = uVar11;
                do {
                  uVar2 = *puVar16;
                  iVar12 = (uint)uVar2 * 0x20 + iVar6;
                  puVar9 = puVar16 + 3;
                  puVar10[-1] = *(undefined4 *)(iVar12 + 8);
                  *puVar10 = *(undefined4 *)(iVar12 + 0xc);
                  puVar10[-3] = *(undefined4 *)(iVar12 + 0x10);
                  puVar10[-2] = *(undefined4 *)(iVar12 + 0x14);
                  puVar10[3] = *(uint *)(param_3 + (uint)uVar2 * 4) | 0xff000000;
                  uVar13 = uVar13 - 1;
                  puVar10[1] = (float)puVar16[1] * _DAT_004c73a4;
                  puVar10[2] = (float)puVar16[2] * _DAT_004c73a4;
                  puVar10 = puVar10 + 8;
                  puVar16 = puVar9;
                } while (uVar13 != 0);
              }
              else {
                puVar10 = &DAT_0057cd0c;
                param_4 = uVar11;
                do {
                  uVar2 = *puVar16;
                  iVar12 = (uint)uVar2 * 0x20 + iVar6;
                  puVar9 = puVar16 + 3;
                  puVar10[-1] = *(undefined4 *)(iVar12 + 8);
                  *puVar10 = *(undefined4 *)(iVar12 + 0xc);
                  puVar10[-3] = *(undefined4 *)(iVar12 + 0x10);
                  puVar10[-2] = *(undefined4 *)(iVar12 + 0x14);
                  puVar10[3] = *(uint *)(param_3 + (uint)uVar2 * 4) & 0xffffff | (uint)bVar1 << 0x18
                  ;
                  param_4 = param_4 - 1;
                  puVar10[1] = (float)puVar16[1] * _DAT_004c73a4;
                  puVar10[2] = (float)puVar16[2] * _DAT_004c73a4;
                  puVar10 = puVar10 + 8;
                  puVar16 = puVar9;
                } while (param_4 != 0);
              }
              thunk_FUN_0043a3f0(&DAT_0057cd00,uVar11);
            }
            else {
              puVar9 = (ushort *)
                       thunk_FUN_00470e80(uVar11,*(byte *)((int)param_1 + 1),puVar16,iVar6,param_3);
            }
          }
          else {
            puVar9 = (ushort *)
                     thunk_FUN_00471760(uVar11,*(byte *)((int)param_1 + 1),puVar16,iVar6,param_3);
          }
        }
      }
      iStack_8 = iStack_8 + -1;
    } while (iStack_8 != 0);
  }
  return;
}


