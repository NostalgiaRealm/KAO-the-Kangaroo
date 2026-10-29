/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004023a1 thunk_FUN_00445a70
 * Signature and identifiers may be inferred. Body: 004023a1-004023a5
 * Decompiler message: 
 */

void thunk_FUN_00445a70(int *param_1)

{
  byte bVar1;
  byte bVar2;
  short sVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  byte *pbVar11;
  byte *pbVar12;
  byte *pbVar13;
  undefined4 *puVar14;
  byte *pbVar15;
  byte *pbStack_20;
  uint uStack_18;
  int iStack_14;
  
  piVar4 = (int *)param_1[0x103];
  iVar5 = *param_1;
  sVar3 = (short)piVar4[1];
  if ((sVar3 != -0xe06) && (sVar3 != -0xd06)) {
    thunk_FUN_0042ec60(s_flxplay__invalid_flx_frame_magic_004d2b2c,sVar3);
  }
  pbVar11 = (byte *)(param_1[0x103] + 0x10);
  iStack_14 = 0;
  if (*(short *)((int)piVar4 + 6) != 0) {
    do {
      pbVar12 = pbVar11 + 6;
      switch(*(undefined2 *)(pbVar11 + 4)) {
      case 4:
        thunk_FUN_004454e0(param_1,pbVar12,0);
        break;
      default:
        thunk_FUN_0042ec60(s_flxplay__invalid_chunk__i_004d2b0c,*(undefined2 *)(pbVar11 + 4));
        break;
      case 7:
        thunk_FUN_00445890(param_1,pbVar12);
        break;
      case 0xb:
        thunk_FUN_004454e0(param_1,pbVar12,2);
        break;
      case 0xc:
        thunk_FUN_00445730(param_1,pbVar12);
        break;
      case 0xd:
        iVar7 = param_1[0x105];
        iVar6 = param_1[0x104];
        puVar14 = (undefined4 *)param_1[0x102];
        for (uVar8 = (uint)(iVar7 * iVar6) >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
          *puVar14 = 0;
          puVar14 = puVar14 + 1;
        }
        for (uVar8 = iVar7 * iVar6 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
          *(undefined1 *)puVar14 = 0;
          puVar14 = (undefined4 *)((int)puVar14 + 1);
        }
        break;
      case 0xf:
        pbVar15 = (byte *)param_1[0x102];
        uStack_18 = 0;
        pbVar13 = pbVar12;
        pbStack_20 = pbVar15;
        if (param_1[0x105] != 0) {
          do {
            uVar8 = 0;
            pbVar13 = pbVar13 + 1;
            if (param_1[0x104] != 0) {
              do {
                bVar1 = *pbVar13;
                uVar9 = (uint)bVar1;
                if ((bVar1 & 0x80) == 0) {
                  bVar2 = pbVar13[1];
                  pbVar13 = pbVar13 + 2;
                  uVar8 = uVar8 + uVar9;
                  if (uVar9 != 0) {
                    for (uVar10 = (uint)(bVar1 >> 2); uVar10 != 0; uVar10 = uVar10 - 1) {
                      *(uint *)pbVar15 = CONCAT22(CONCAT11(bVar2,bVar2),CONCAT11(bVar2,bVar2));
                      pbVar15 = pbVar15 + 4;
                    }
                    for (uVar10 = uVar9 & 3; uVar10 != 0; uVar10 = uVar10 - 1) {
                      *pbVar15 = bVar2;
                      pbVar15 = pbVar15 + 1;
                    }
                    pbVar15 = pbStack_20 + uVar9;
                    pbStack_20 = pbVar15;
                  }
                }
                else {
                  iVar7 = 0x100 - uVar9;
                  uVar8 = uVar8 + iVar7;
                  pbVar13 = pbVar13 + 1;
                  for (; iVar7 != 0; iVar7 = iVar7 + -1) {
                    *pbVar15 = *pbVar13;
                    pbVar15 = pbVar15 + 1;
                    pbVar13 = pbVar13 + 1;
                    pbStack_20 = pbVar15;
                  }
                }
              } while (uVar8 < (uint)param_1[0x104]);
            }
            uStack_18 = uStack_18 + 1;
          } while (uStack_18 < (uint)param_1[0x105]);
        }
        break;
      case 0x10:
        iVar7 = param_1[0x105];
        iVar6 = param_1[0x104];
        pbVar15 = pbVar12;
        pbVar13 = (byte *)param_1[0x102];
        for (uVar8 = (uint)(iVar7 * iVar6) >> 2; uVar8 != 0; uVar8 = uVar8 - 1) {
          *(undefined4 *)pbVar13 = *(undefined4 *)pbVar15;
          pbVar15 = pbVar15 + 4;
          pbVar13 = pbVar13 + 4;
        }
        for (uVar8 = iVar7 * iVar6 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
          *pbVar13 = *pbVar15;
          pbVar15 = pbVar15 + 1;
          pbVar13 = pbVar13 + 1;
        }
        break;
      case 0x12:
        break;
      }
      iStack_14 = iStack_14 + 1;
      pbVar11 = pbVar12 + *(int *)pbVar11 + -6;
    } while (iStack_14 < (int)(uint)*(ushort *)((int)piVar4 + 6));
  }
  iVar7 = param_1[0x106];
  param_1[0x103] = param_1[0x103] + *piVar4;
  param_1[0x106] = iVar7 + 1U;
  if (iVar7 + 1U == (uint)*(ushort *)(iVar5 + 6)) {
    param_1[0x106] = 0;
    param_1[0x103] = *(int *)(iVar5 + 0x50) + *param_1;
  }
  return;
}

