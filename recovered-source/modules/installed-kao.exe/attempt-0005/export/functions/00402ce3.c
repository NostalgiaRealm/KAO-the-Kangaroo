/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00402ce3 thunk_FUN_00473140
 * Signature and identifiers may be inferred. Body: 00402ce3-00402ce7
 * Decompiler message: 
 */

undefined4 __thiscall thunk_FUN_00473140(int param_1,byte *param_2,char *param_3)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte *_Str2;
  char *pcVar9;
  undefined4 *puVar10;
  char *pcVar11;
  bool bVar12;
  int iStack_8;
  
  iVar8 = 0;
  iVar3 = *(int *)(param_1 + 0x14);
  iStack_8 = 0;
  iVar4 = *(int *)(param_1 + 0x18);
  if (0 < *(int *)(iVar4 + 4)) {
    do {
      puVar10 = (undefined4 *)(*(int *)(iVar4 + 8) + iVar8);
      _Str2 = (byte *)*puVar10;
      pbVar5 = param_2;
      if (*(int *)(param_1 + 0x10) == 0) {
        do {
          bVar2 = *pbVar5;
          bVar12 = bVar2 < *_Str2;
          if (bVar2 != *_Str2) {
LAB_004731ab:
            iVar4 = (1 - (uint)bVar12) - (uint)(bVar12 != 0);
            goto LAB_004731b0;
          }
          if (bVar2 == 0) break;
          bVar2 = pbVar5[1];
          bVar12 = bVar2 < _Str2[1];
          if (bVar2 != _Str2[1]) goto LAB_004731ab;
          _Str2 = _Str2 + 2;
          pbVar5 = pbVar5 + 2;
        } while (bVar2 != 0);
        iVar4 = 0;
      }
      else {
        iVar4 = __strcmpi((char *)param_2,(char *)_Str2);
      }
LAB_004731b0:
      if (iVar4 == 0) {
        puVar10[2] = 1;
        if (puVar10 == (undefined4 *)0x0) {
          return 0;
        }
        uVar6 = 0xffffffff;
        pcVar9 = (char *)puVar10[1];
        goto code_r0x0047321a;
      }
      iVar4 = *(int *)(param_1 + 0x18);
      iStack_8 = iStack_8 + 1;
      iVar8 = iVar8 + 0xc;
    } while (iStack_8 < *(int *)(iVar4 + 4));
  }
  if (iVar3 != 0) {
    return 0;
  }
  thunk_FUN_0042ec60(s__s__key___s____s__not_found__004dc5cc,*(undefined4 *)(param_1 + 0xc),
                     *(undefined4 *)(*(int *)(param_1 + 0x18) + 0xc),param_2);
  return 0;
  while( true ) {
    uVar6 = uVar6 - 1;
    pcVar11 = pcVar9 + 1;
    cVar1 = *pcVar9;
    pcVar9 = pcVar11;
    if (cVar1 == '\0') break;
code_r0x0047321a:
    pcVar11 = pcVar9;
    if (uVar6 == 0) break;
  }
  uVar6 = ~uVar6;
  pcVar9 = pcVar11 + -uVar6;
  for (uVar7 = uVar6 >> 2; uVar7 != 0; uVar7 = uVar7 - 1) {
    *(undefined4 *)param_3 = *(undefined4 *)pcVar9;
    pcVar9 = pcVar9 + 4;
    param_3 = param_3 + 4;
  }
  for (uVar6 = uVar6 & 3; uVar6 != 0; uVar6 = uVar6 - 1) {
    *param_3 = *pcVar9;
    pcVar9 = pcVar9 + 1;
    param_3 = param_3 + 1;
  }
  return 1;
}

