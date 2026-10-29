/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402da6 thunk_FUN_004a4b30
 * Signature and identifiers may be inferred. Body: 00402da6-00402daa
 * Decompiler message: 
 */

uint __thiscall thunk_FUN_004a4b30(int param_1,byte *param_2,int param_3)

{
  byte bVar1;
  char *pcVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  byte *pbVar10;
  bool bVar11;
  undefined3 uVar5;
  
  pbVar4 = *(byte **)(param_1 + 0x10);
  pbVar6 = *(byte **)(param_1 + 0xc);
  if (pbVar4 < pbVar6) {
    do {
      *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
      uVar8 = 0;
      uVar9 = 0;
      if (pbVar4 < pbVar6) {
        do {
          bVar1 = (pbVar4 + 1)[*(int *)(param_1 + 8) + -1];
          *(byte **)(param_1 + 0x10) = pbVar4 + 1;
          uVar9 = uVar8;
          if (bVar1 == 10) break;
          if (param_3 - 1U < uVar8) {
            thunk_FUN_004a4a50(param_1,s_Buffer_overflow__004df948);
          }
          uVar9 = uVar8 + 1;
          param_2[uVar8] = bVar1;
          pbVar4 = *(byte **)(param_1 + 0x10);
          uVar8 = uVar9;
        } while (pbVar4 < *(byte **)(param_1 + 0xc));
      }
      param_2[uVar9] = 0;
      pcVar2 = _strchr((char *)param_2,0x3b);
      if (pcVar2 != (char *)0x0) {
        *pcVar2 = '\0';
      }
      pcVar2 = _strstr((char *)param_2,&DAT_004d3634);
      if (pcVar2 != (char *)0x0) {
        *pcVar2 = '\0';
      }
      pbVar3 = (byte *)thunk_FUN_0042ef00(param_2);
      pbVar10 = &DAT_004df944;
      pbVar4 = pbVar3;
      pbVar6 = pbVar3;
      do {
        bVar1 = *pbVar6;
        uVar5 = (undefined3)((uint)pbVar4 >> 8);
        pbVar4 = (byte *)CONCAT31(uVar5,bVar1);
        bVar11 = bVar1 < *pbVar10;
        if (bVar1 != *pbVar10) {
LAB_004a4bee:
          iVar7 = (1 - (uint)bVar11) - (uint)(bVar11 != 0);
          goto LAB_004a4bf3;
        }
        if (bVar1 == 0) break;
        bVar1 = pbVar6[1];
        pbVar4 = (byte *)CONCAT31(uVar5,bVar1);
        bVar11 = bVar1 < pbVar10[1];
        if (bVar1 != pbVar10[1]) goto LAB_004a4bee;
        pbVar6 = pbVar6 + 2;
        pbVar10 = pbVar10 + 2;
      } while (bVar1 != 0);
      iVar7 = 0;
LAB_004a4bf3:
      if (iVar7 == 0) break;
      uVar8 = 0xffffffff;
      do {
        pbVar4 = pbVar3;
        if (uVar8 == 0) break;
        uVar8 = uVar8 - 1;
        pbVar4 = pbVar3 + 1;
        bVar1 = *pbVar3;
        pbVar3 = pbVar4;
      } while (bVar1 != 0);
      uVar8 = ~uVar8;
      pbVar4 = pbVar4 + -uVar8;
      pbVar6 = param_2;
      for (uVar9 = uVar8 >> 2; uVar9 != 0; uVar9 = uVar9 - 1) {
        *(undefined4 *)pbVar6 = *(undefined4 *)pbVar4;
        pbVar4 = pbVar4 + 4;
        pbVar6 = pbVar6 + 4;
      }
      for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
        *pbVar6 = *pbVar4;
        pbVar4 = pbVar4 + 1;
        pbVar6 = pbVar6 + 1;
      }
      if ((*(char *)(param_1 + 0x14) != '\0') || (*param_2 != 0)) {
        return 1;
      }
      pbVar4 = *(byte **)(param_1 + 0x10);
      pbVar6 = *(byte **)(param_1 + 0xc);
    } while (pbVar4 < pbVar6);
  }
  return (uint)pbVar4 & 0xffffff00;
}

