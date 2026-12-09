/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040137f thunk_FUN_004117c0
 * Signature and identifiers may be inferred. Body: 0040137f-00401383
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void thunk_FUN_004117c0(int param_1)

{
  ushort *puVar1;
  float *pfVar2;
  int iVar3;
  
  iVar3 = 0;
  puVar1 = *(ushort **)(param_1 + 0x1c);
  if (0 < *(int *)(param_1 + 4)) {
    do {
      pfVar2 = (float *)((uint)*puVar1 * 0x10 + *(int *)(param_1 + 0x24));
      _DAT_00647e48 = (int)ROUND((*pfVar2 * 0.4 + 0.5) * 255.0);
      *(undefined1 *)(puVar1 + 1) = DAT_00647e48;
      _DAT_00647e48 = (int)ROUND((pfVar2[1] * 0.4 + 0.5) * 255.0);
      *(undefined1 *)((int)puVar1 + 3) = DAT_00647e48;
      pfVar2 = (float *)((uint)puVar1[2] * 0x10 + *(int *)(param_1 + 0x24));
      _DAT_00647e48 = (int)ROUND((*pfVar2 * 0.4 + 0.5) * 255.0);
      *(undefined1 *)(puVar1 + 3) = DAT_00647e48;
      _DAT_00647e48 = (int)ROUND((pfVar2[1] * 0.4 + 0.5) * 255.0);
      *(undefined1 *)((int)puVar1 + 7) = DAT_00647e48;
      pfVar2 = (float *)((uint)puVar1[4] * 0x10 + *(int *)(param_1 + 0x24));
      _DAT_00647e48 = (int)ROUND((*pfVar2 * 0.4 + 0.5) * 255.0);
      *(undefined1 *)(puVar1 + 5) = DAT_00647e48;
      _DAT_00647e48 = (int)ROUND((pfVar2[1] * 0.4 + 0.5) * 255.0);
      *(undefined1 *)((int)puVar1 + 0xb) = DAT_00647e48;
      puVar1 = puVar1 + 8;
      iVar3 = iVar3 + 1;
    } while (iVar3 < *(int *)(param_1 + 4));
  }
  return;
}

