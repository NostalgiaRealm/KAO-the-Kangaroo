/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041c7b4 FUN_0041c7b4
 * Signature and identifiers may be inferred. Body: 0041c7b4-0041c86b
 * Decompiler message: 
 */

void FUN_0041c7b4(int param_1)

{
  int iVar1;
  HPALETTE pHVar2;
  HDC pHVar3;
  int iVar4;
  int iVar5;
  char cVar6;
  
  iVar1 = *(int *)(param_1 + 0x20);
  if (*(char *)(param_1 + 0x28) != '\0') {
    return;
  }
  if (*(int *)(iVar1 + 0x10) != 0) {
    return;
  }
  if (*(int *)(iVar1 + 0x14) == 0) {
    return;
  }
  if (*(int *)(iVar1 + 0x14) == *(int *)(iVar1 + 8)) {
    FUN_0041b224(*(int *)(iVar1 + 0x14));
  }
  pHVar2 = FUN_00418a0c(*(HGDIOBJ *)(iVar1 + 0x14),(undefined4 *)0x0,
                        1 << ((byte)*(undefined2 *)(iVar1 + 0x3e) & 0x1f));
  *(HPALETTE *)(iVar1 + 0x10) = pHVar2;
  if (pHVar2 != (HPALETTE)0x0) {
    return;
  }
  pHVar3 = GetDC((HWND)0x0);
  pHVar3 = (HDC)FUN_0041831c((int)pHVar3);
  if (*(char *)(iVar1 + 0x71) == '\0') {
    iVar4 = GetDeviceCaps(pHVar3,0xc);
    iVar5 = GetDeviceCaps(pHVar3,0xe);
    if ((int)((uint)*(ushort *)(iVar1 + 0x2a) * (uint)*(ushort *)(iVar1 + 0x28)) <= iVar4 * iVar5) {
      cVar6 = '\0';
      goto LAB_0041c845;
    }
  }
  cVar6 = '\x01';
LAB_0041c845:
  *(char *)(iVar1 + 0x71) = cVar6;
  if (cVar6 != '\0') {
    pHVar2 = CreateHalftonePalette(pHVar3);
    *(HPALETTE *)(iVar1 + 0x10) = pHVar2;
  }
  ReleaseDC((HWND)0x0,pHVar3);
  if (*(int *)(iVar1 + 0x10) == 0) {
    *(undefined1 *)(param_1 + 0x28) = 1;
  }
  return;
}

