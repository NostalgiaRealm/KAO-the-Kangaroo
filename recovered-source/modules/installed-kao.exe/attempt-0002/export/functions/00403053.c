/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00403053 thunk_FUN_004addf0
 * Signature and identifiers may be inferred. Body: 00403053-00403057
 * Decompiler message: 
 */

void thunk_FUN_004addf0(int param_1,undefined4 *param_2,byte param_3)

{
  undefined4 *puVar1;
  int iVar2;
  undefined4 *puVar3;
  byte *pbVar4;
  byte *pbVar5;
  int iVar6;
  uint uVar7;
  undefined1 *puVar8;
  undefined4 *puVar9;
  undefined4 *puVar10;
  int iStack_18;
  int iStack_14;
  uint uStack_10;
  
  iVar6 = param_1 * 0x110;
  if ((undefined4 *)*(int *)(&DAT_00645260 + iVar6) != param_2) {
    if (param_2 == (undefined4 *)0x2) {
      if ((*(int *)(&DAT_00645260 + iVar6) != 4) || ((&DAT_00645354)[iVar6] != param_3)) {
        param_2 = *(undefined4 **)(&DAT_00645270 + iVar6);
        pbVar5 = (byte *)(&DAT_0064526c)[param_1 * 0x44];
        iStack_14 = 0;
        puVar1 = (undefined4 *)
                 (DAT_006473c8 +
                 (*(int *)(&DAT_00645254 + iVar6) * DAT_00632c88 + *(int *)(&DAT_00645250 + iVar6))
                 * 4);
        if (0 < *(int *)(&DAT_0064525c + iVar6)) {
          do {
            iVar2 = *(int *)(&DAT_00645258 + iVar6);
            puVar3 = param_2;
            puVar9 = puVar1;
            if (param_3 == 0) {
              for (; iVar2 != 0; iVar2 = iVar2 + -1) {
                *puVar9 = *puVar3;
                puVar3 = puVar3 + 1;
                puVar9 = puVar9 + 1;
              }
            }
            else {
              pbVar4 = pbVar5;
              puVar3 = puVar1;
              if (param_3 == 0xff) {
                for (; iVar2 != 0; iVar2 = iVar2 + -1) {
                  *puVar3 = *(undefined4 *)pbVar4;
                  pbVar4 = pbVar4 + 4;
                  puVar3 = puVar3 + 1;
                }
              }
              else {
                uStack_10 = (uint)(byte)(-param_3 - 1);
                if (iVar2 != 0) {
                  puVar8 = (undefined1 *)((int)puVar1 + 2);
                  iVar2 = (int)param_2 - (int)pbVar5;
                  iStack_18 = *(int *)(&DAT_00645258 + iVar6);
                  do {
                    if (*(int *)pbVar4 == *(int *)(pbVar4 + iVar2)) {
                      *(int *)(puVar8 + -2) = *(int *)pbVar4;
                    }
                    else {
                      uVar7 = (uint)param_3;
                      *puVar8 = (char)(((byte)puVar8[(int)pbVar5 - (int)puVar1] * uVar7 +
                                       (byte)puVar8[(int)param_2 - (int)puVar1] * uStack_10) / 0xff)
                      ;
                      puVar8[-1] = (char)((pbVar4[iVar2 + 1] * uStack_10 + pbVar4[1] * uVar7) / 0xff
                                         );
                      puVar8[-2] = (char)((pbVar4[iVar2] * uStack_10 + *pbVar4 * uVar7) / 0xff);
                    }
                    pbVar4 = pbVar4 + 4;
                    puVar8 = puVar8 + 4;
                    iStack_18 = iStack_18 + -1;
                  } while (iStack_18 != 0);
                }
              }
            }
            pbVar5 = pbVar5 + *(int *)(&DAT_00645258 + iVar6) * 4;
            param_2 = param_2 + *(int *)(&DAT_00645258 + iVar6);
            puVar1 = puVar1 + DAT_00632c88;
            iStack_14 = iStack_14 + 1;
          } while (iStack_14 < *(int *)(&DAT_0064525c + iVar6));
        }
        *(undefined4 *)(&DAT_00645260 + iVar6) = 4;
        (&DAT_00645354)[iVar6] = param_3;
        return;
      }
    }
    else {
      puVar3 = (undefined4 *)(&DAT_00645268)[param_1 * 0x44 + (int)param_2];
      _param_3 = 0;
      puVar1 = (undefined4 *)
               (DAT_006473c8 +
               (*(int *)(&DAT_00645254 + iVar6) * DAT_00632c88 + *(int *)(&DAT_00645250 + iVar6)) *
               4);
      if (0 < *(int *)(&DAT_0064525c + iVar6)) {
        uVar7 = *(int *)(&DAT_00645258 + iVar6) << 2;
        do {
          puVar9 = puVar3;
          puVar10 = puVar1;
          for (uVar7 = uVar7 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
            *puVar10 = *puVar9;
            puVar9 = puVar9 + 1;
            puVar10 = puVar10 + 1;
          }
          for (iVar2 = 0; iVar2 != 0; iVar2 = iVar2 + -1) {
            *(undefined1 *)puVar10 = *(undefined1 *)puVar9;
            puVar9 = (undefined4 *)((int)puVar9 + 1);
            puVar10 = (undefined4 *)((int)puVar10 + 1);
          }
          uVar7 = *(int *)(&DAT_00645258 + iVar6) * 4;
          puVar1 = puVar1 + DAT_00632c88;
          puVar3 = puVar3 + *(int *)(&DAT_00645258 + iVar6);
          _param_3 = _param_3 + 1;
        } while (_param_3 < *(int *)(&DAT_0064525c + iVar6));
      }
      *(undefined4 **)(&DAT_00645260 + iVar6) = param_2;
    }
  }
  return;
}

