/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 100010af thunk_FUN_100069b0
 * Signature and identifiers may be inferred. Body: 100010af-100010b3
 * Decompiler message: 
 */

void __cdecl thunk_FUN_100069b0(uint *param_1,uint *param_2,int param_3,int param_4,int param_5)

{
  int *piVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  uint uVar7;
  undefined2 uVar8;
  undefined2 uVar9;
  int extraout_EDX;
  int iVar10;
  uint *puVar11;
  int iVar12;
  uint *puStack_10;
  uint uStack_c;
  uint uStack_8;
  
  puVar6 = param_2;
  iVar12 = 0;
  iVar4 = *(int *)(param_4 + 0x10);
  iVar5 = *(int *)(param_4 + 0x20);
  uStack_8 = 0;
  if (*(int *)(param_4 + 0x1c) != 0) {
    do {
      uStack_c = 0;
      if (*(int *)(param_4 + 0x18) != 0) {
        piVar1 = &DAT_10025d40 + iVar4 * 8;
        puVar11 = param_1;
        param_2 = param_1;
        puStack_10 = param_1;
        do {
          iVar10 = *piVar1;
          if ((iVar10 == 8) && (param_3 != 0)) {
            iVar10 = 0;
            *(undefined1 *)param_2 = *(undefined1 *)(iVar12 + (int)puVar6);
            param_2 = (uint *)((int)param_2 + 1);
            iVar12 = iVar12 + 1;
          }
          if (*piVar1 == 0x10) {
            uVar8 = (undefined2)((uint)iVar4 >> 0x10);
            if ((param_3 != 0) && (iVar10 = iVar5, iVar5 == 0)) {
              uVar7 = (uint)*(byte *)(iVar12 + (int)puVar6);
              uVar7 = thunk_FUN_10007070((uint)*(byte *)(param_3 + uVar7 * 4 + 2),
                                         CONCAT22(uVar8,(ushort)*(byte *)(param_3 + 1 + uVar7 * 4)),
                                         (uint)*(byte *)(param_3 + uVar7 * 4),0,iVar4);
              *(short *)puVar11 = (short)uVar7;
              puVar11 = (uint *)((int)puVar11 + 2);
              iVar12 = iVar12 + 1;
              iVar10 = extraout_EDX;
            }
            if (*piVar1 == 0x10) {
              if ((param_3 != 0) && (iVar10 = iVar5, iVar5 != 0)) {
                pbVar2 = (byte *)(iVar12 + (int)puVar6);
                iVar12 = iVar12 + 1;
                iVar10 = 0;
                *(undefined2 *)puVar11 = *(undefined2 *)(param_4 + 0x28 + (uint)*pbVar2 * 2);
                puVar11 = (uint *)((int)puVar11 + 2);
              }
              if ((*piVar1 == 0x10) && (param_3 == 0)) {
                uVar9 = (undefined2)((uint)piVar1 >> 0x10);
                uVar7 = thunk_FUN_10007070(CONCAT22(uVar9,(ushort)*(byte *)(iVar12 + 2 + (int)puVar6
                                                                           )),
                                           CONCAT22(uVar8,(ushort)*(byte *)(iVar12 + 1 + (int)puVar6
                                                                           )),
                                           CONCAT22((short)((uint)iVar10 >> 0x10),
                                                    (ushort)*(byte *)(iVar12 + (int)puVar6)),
                                           CONCAT22(uVar9,(ushort)*(byte *)(iVar12 + 3 + (int)puVar6
                                                                           )),iVar4);
                *(short *)puVar11 = (short)uVar7;
                puVar11 = (uint *)((int)puVar11 + 2);
                iVar12 = iVar12 + 4;
              }
            }
          }
          if ((*piVar1 == 0x20) && (param_3 != 0)) {
            pbVar2 = (byte *)(iVar12 + (int)puVar6);
            puVar3 = (undefined1 *)(param_3 + (uint)*pbVar2 * 4);
            iVar12 = iVar12 + 1;
            *puStack_10 = (uint)CONCAT21(CONCAT11(*(undefined1 *)(param_3 + 2 + (uint)*pbVar2 * 4),
                                                  puVar3[1]),*puVar3);
            puStack_10 = puStack_10 + 1;
          }
          uStack_c = uStack_c + 1;
        } while (uStack_c < *(uint *)(param_4 + 0x18));
      }
      uStack_8 = uStack_8 + 1;
      param_1 = (uint *)((int)param_1 + param_5);
    } while (uStack_8 < *(uint *)(param_4 + 0x1c));
  }
  return;
}

