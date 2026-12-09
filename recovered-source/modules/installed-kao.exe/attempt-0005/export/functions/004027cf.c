/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004027cf thunk_FUN_00445730
 * Signature and identifiers may be inferred. Body: 004027cf-004027d3
 * Decompiler message: 
 */

void thunk_FUN_00445730(int param_1,ushort *param_2)

{
  byte bVar1;
  ushort uVar2;
  ushort *puVar3;
  byte *pbVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  byte *pbVar8;
  ushort *puVar9;
  byte *pbVar10;
  int iStack_c;
  
  pbVar4 = (byte *)((uint)*param_2 * *(int *)(param_1 + 0x410) + *(int *)(param_1 + 0x408));
  puVar9 = param_2 + 2;
  if (param_2[1] != 0) {
    iStack_c = (ushort)(param_2[1] - 1) + 1;
    do {
      uVar2 = *puVar9;
      puVar9 = (ushort *)((int)puVar9 + 1);
      pbVar8 = pbVar4;
      for (uVar5 = (uint)(byte)uVar2; uVar5 != 0; uVar5 = uVar5 - 1) {
        uVar6 = (uint)*(byte *)((int)puVar9 + 1);
        pbVar8 = pbVar8 + (byte)*puVar9;
        puVar3 = puVar9 + 1;
        if ((*(byte *)((int)puVar9 + 1) & 0x80) == 0) {
          for (; puVar9 = puVar3, uVar6 != 0; uVar6 = uVar6 - 1) {
            *pbVar8 = (byte)*puVar9;
            pbVar8 = pbVar8 + 1;
            puVar3 = (ushort *)((int)puVar9 + 1);
          }
        }
        else {
          bVar1 = (byte)puVar9[1];
          uVar6 = 0x100 - uVar6;
          puVar9 = (ushort *)((int)puVar9 + 3);
          if (uVar6 != 0) {
            pbVar10 = pbVar8;
            for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
              *(uint *)pbVar10 = CONCAT22(CONCAT11(bVar1,bVar1),CONCAT11(bVar1,bVar1));
              pbVar10 = pbVar10 + 4;
            }
            for (uVar7 = uVar6 & 3; uVar7 != 0; uVar7 = uVar7 - 1) {
              *pbVar10 = bVar1;
              pbVar10 = pbVar10 + 1;
            }
            pbVar8 = pbVar8 + uVar6;
          }
        }
      }
      pbVar4 = pbVar4 + *(int *)(param_1 + 0x410);
      iStack_c = iStack_c + -1;
    } while (iStack_c != 0);
  }
  return;
}

