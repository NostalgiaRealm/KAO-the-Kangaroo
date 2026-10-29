/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401186 thunk_FUN_0046d8f0
 * Signature and identifiers may be inferred. Body: 00401186-0040118a
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_0046d8f0(int param_1,int param_2,char param_3,int param_4,undefined4 param_5)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  int iVar6;
  ushort *puVar7;
  uint *puVar8;
  byte *pbVar9;
  int iVar10;
  ushort *puVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  byte *pbVar16;
  uint uStack_158;
  uint uStack_154;
  int iStack_150;
  int iStack_14c;
  int iStack_148;
  uint auStack_140 [32];
  uint auStack_c0 [48];
  
  if (param_3 == -1) {
    if (param_4 == 0) {
      pbVar16 = *(byte **)(param_1 + 0x1c8);
      iStack_148 = *(int *)(param_1 + 0x1d0);
    }
    else {
      pbVar16 = (byte *)(*(int *)(param_1 + 0x1c8) + (*(uint *)(param_1 + 0x1cc) & 0xfffffffe));
      iStack_148 = *(int *)(param_1 + 0x1dc);
    }
  }
  else {
    if (param_4 == 0) {
      return;
    }
    pbVar16 = *(byte **)(param_1 + 0x1c8);
    iStack_148 = *(int *)(param_1 + 0x1dc) + *(int *)(param_1 + 0x1d0);
  }
  _DAT_0057d500 = param_1;
  DAT_0057d504 = param_5;
  _DAT_004dc5c8 = param_4;
  if (DAT_00632cb0 == 0) {
    if (param_2 == 0) {
      thunk_FUN_00470a50(pbVar16,iStack_148,*(undefined4 *)(param_1 + 0x11c),
                         *(undefined4 *)(param_1 + 0x3c),param_3);
    }
    else {
      iVar6 = *(int *)(param_1 + 0x3c);
      uVar4 = *(undefined4 *)(param_1 + 0x11c);
      iStack_14c = iVar6;
      if (-1 < iStack_148 + -1) {
        do {
          uVar12 = (uint)(*(ushort *)(pbVar16 + 2) >> 3);
          pbVar9 = pbVar16 + 4;
          if (pbVar16 != (byte *)0x0) {
            thunk_FUN_0046dda0(pbVar16,param_3,1);
          }
          for (; pbVar16 = pbVar9, uVar12 != 0; uVar12 = uVar12 - 1) {
            uVar15 = *(uint *)(iVar6 + 0x18);
            uVar13 = (uint)*pbVar16;
            iStack_150 = uVar13 * 3 + -7;
            uVar14 = uVar15;
            if (0 < iStack_150) {
              puVar8 = (uint *)(iVar6 + 0x38);
              do {
                uVar5 = *puVar8;
                puVar8 = puVar8 + 8;
                uVar15 = uVar15 | uVar5;
                uVar14 = uVar14 & uVar5;
                iStack_150 = iStack_150 + -1;
              } while (iStack_150 != 0);
            }
            if (uVar14 == 0) {
              if ((uVar15 & 0x10) == 0) {
                if ((uVar15 & 0x20) == 0) {
                  bVar1 = pbVar16[1];
                  pbVar16 = pbVar16 + 2;
                  uStack_154 = 2;
                  if (2 < uVar13) {
                    do {
                      if ((uStack_154 & 1) == 0) {
                        thunk_FUN_0046e120(bVar1,pbVar16,iVar6,uVar4);
                      }
                      else {
                        thunk_FUN_0046df10(bVar1,pbVar16,iVar6,uVar4);
                      }
                      pbVar16 = pbVar16 + 6;
                      iVar6 = iVar6 + 0x60;
                      uStack_154 = uStack_154 + 1;
                    } while (uStack_154 < uVar13);
                  }
                  pbVar9 = pbVar16 + 0xc;
                }
                else {
                  pbVar9 = (byte *)thunk_FUN_0046e330(uVar13,pbVar16[1],pbVar16 + 2,iVar6,uVar4);
                  iStack_14c = iVar6;
                }
              }
              else {
                pbVar9 = (byte *)thunk_FUN_0046f5b0(uVar13,pbVar16[1],pbVar16 + 2,iVar6,uVar4);
                iStack_14c = iVar6;
              }
            }
            else {
              pbVar9 = pbVar16 + uVar13 * 6 + 2;
              iStack_14c = iVar6;
            }
            iVar6 = iStack_14c + (uVar13 * 3 + -6) * 0x20;
            iStack_14c = iVar6;
          }
          iStack_148 = iStack_148 + -1;
        } while (iStack_148 != 0);
        return;
      }
    }
  }
  else if (param_4 == 0) {
    (*DAT_005ccda8)(3,0);
    uStack_158 = 0;
    if (*(int *)(param_1 + 0x58) != 0) {
      iStack_150 = 0;
      do {
        uVar12 = 0;
        iVar6 = iStack_150 + *(int *)(param_1 + 0x4c);
        uVar15 = 0xffffffff;
        iVar10 = ((*(byte *)(iVar6 + 0x18) & 0x40) >> 6) + 3;
        if (iVar10 != 0) {
          iVar3 = *(int *)(param_1 + 0x3c);
          puVar7 = (ushort *)(iVar6 + 0x10);
          puVar11 = puVar7;
          uStack_154 = iVar10;
          do {
            uVar2 = *puVar11;
            puVar11 = puVar11 + 1;
            uVar14 = *(uint *)((uint)uVar2 * 0x20 + 0x18 + iVar3);
            uVar12 = uVar12 | uVar14;
            uVar15 = uVar15 & uVar14;
            uStack_154 = uStack_154 + -1;
          } while (uStack_154 != 0);
          if (uVar15 == 0) {
            puVar8 = auStack_140 + 1;
            iVar6 = iVar10;
            do {
              uVar2 = *puVar7;
              puVar8[5] = (((byte)((char)uStack_158 * '(') | 0xffffff00) << 8 |
                          (ushort)((char)((char)uStack_158 + '\x01') * 0x28) & 0xff) << 8 |
                          (ushort)((char)((char)uStack_158 + '\x02') * 0x28) & 0xff;
              uVar15 = (uint)uVar2 * 0x20 + iVar3;
              puVar7 = puVar7 + 1;
              puVar8[-1] = *(uint *)(uVar15 + 0x10);
              *puVar8 = *(uint *)(uVar15 + 0x14);
              puVar8[1] = *(uint *)(uVar15 + 8);
              puVar8[2] = *(uint *)(uVar15 + 0xc);
              puVar8[3] = 0;
              puVar8[4] = 0;
              puVar8[6] = uVar15;
              iVar6 = iVar6 + -1;
              puVar8 = puVar8 + 8;
            } while (iVar6 != 0);
            if ((uVar12 & 0x10) == 0) {
              puVar8 = auStack_140;
            }
            else {
              iVar10 = thunk_FUN_00495520(auStack_c0,auStack_140,iVar10,0);
              puVar8 = auStack_c0;
              if (iVar10 < 3) goto LAB_0046dad4;
            }
            thunk_FUN_00439550(puVar8,iVar10);
          }
        }
LAB_0046dad4:
        uStack_158 = uStack_158 + 1;
        iStack_150 = iStack_150 + 0x20;
        if (*(uint *)(param_1 + 0x58) <= uStack_158) {
          return;
        }
      } while( true );
    }
  }
  return;
}

