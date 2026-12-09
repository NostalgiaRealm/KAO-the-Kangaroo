/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401f28 thunk_FUN_00494980
 * Signature and identifiers may be inferred. Body: 00401f28-00401f2c
 * Decompiler message: 
 */

void thunk_FUN_00494980(int param_1)

{
  uint uVar1;
  byte *pbVar2;
  byte *pbVar3;
  byte *pbVar4;
  byte *pbVar5;
  int iVar6;
  bool bVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  uint uStack_8;
  
  iVar8 = param_1;
  thunk_FUN_00494500(param_1);
  iVar9 = 0;
  if ((*(int *)(param_1 + 0xc) == 1) && (0 < *(int *)(param_1 + 0x2040))) {
    uStack_8 = 1;
    do {
      iVar10 = *(int *)(iVar8 + 0x203c);
      param_1 = 0;
      if (0 < iVar10) {
        do {
          uVar1 = *(int *)(iVar8 + 0x2040) - 1;
          iVar6 = *(int *)(iVar8 + 0x2048);
          pbVar2 = (byte *)((uStack_8 & uVar1) * iVar10 + iVar6 + param_1);
          pbVar3 = (byte *)((uStack_8 + 1 & uVar1) * iVar10 + iVar6 + param_1);
          pbVar4 = (byte *)(iVar6 + -1 + iVar9);
          pbVar5 = (byte *)(iVar6 + 1 + iVar9);
          iVar9 = iVar9 + 1;
          param_1 = param_1 + 1;
          *(undefined1 *)(iVar6 + -1 + iVar9) =
               *(undefined1 *)
                (*pbVar5 + 0x2d54 + (uint)*pbVar4 + iVar8 + (uint)*pbVar2 + (uint)*pbVar3);
          iVar10 = *(int *)(iVar8 + 0x203c);
        } while (param_1 < iVar10);
      }
      bVar7 = (int)uStack_8 < *(int *)(iVar8 + 0x2040);
      uStack_8 = uStack_8 + 1;
    } while (bVar7);
  }
  if ((*(int *)(iVar8 + 0xc) == 0) && (0 < *(int *)(iVar8 + 0x2040))) {
    uStack_8 = 1;
    do {
      iVar10 = *(int *)(iVar8 + 0x203c);
      param_1 = 0;
      if (0 < iVar10) {
        do {
          uVar1 = *(int *)(iVar8 + 0x2040) - 1;
          iVar6 = *(int *)(iVar8 + 0x2048);
          pbVar2 = (byte *)((uStack_8 & uVar1) * iVar10 + iVar6 + param_1);
          pbVar3 = (byte *)((uStack_8 - 2 & uVar1) * iVar10 + iVar6 + param_1);
          pbVar4 = (byte *)(iVar6 + -1 + iVar9);
          pbVar5 = (byte *)(iVar6 + 1 + iVar9);
          iVar9 = iVar9 + 1;
          param_1 = param_1 + 1;
          *(undefined1 *)(iVar6 + -1 + iVar9) =
               *(undefined1 *)
                (*pbVar5 + 0x2d54 + (uint)*pbVar4 + iVar8 + (uint)*pbVar2 + (uint)*pbVar3);
          iVar10 = *(int *)(iVar8 + 0x203c);
        } while (param_1 < iVar10);
      }
      bVar7 = (int)uStack_8 < *(int *)(iVar8 + 0x2040);
      uStack_8 = uStack_8 + 1;
    } while (bVar7);
  }
  return;
}

