/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10005408 FUN_10005408
 * Signature and identifiers may be inferred. Body: 10005408-1000569c
 * Decompiler message: 
 */

HPALETTE __cdecl FUN_10005408(ushort *param_1)

{
  ushort uVar1;
  int iVar2;
  ushort uVar3;
  LOGPALETTE *pLVar4;
  BYTE *local_28;
  BYTE local_20;
  BYTE local_1c;
  BYTE local_14;
  HPALETTE local_c;
  
  local_c = (HPALETTE)0x0;
  if (param_1 == (ushort *)0x0) {
    local_c = (HPALETTE)0x0;
  }
  else {
    iVar2 = *(int *)param_1;
    local_28 = (BYTE *)((uint)*param_1 + (int)param_1);
    uVar3 = FUN_10004eeb((int *)param_1);
    if (uVar3 == 0) {
      if ((param_1[7] == 0x18) &&
         (pLVar4 = (LOGPALETTE *)FUN_1000ba10(0x408), pLVar4 != (LOGPALETTE *)0x0)) {
        pLVar4->palNumEntries = 0x100;
        pLVar4->palVersion = 0x300;
        local_14 = '\0';
        local_1c = '\0';
        local_20 = '\0';
        for (uVar3 = 0; uVar3 < pLVar4->palNumEntries; uVar3 = uVar3 + 1) {
          pLVar4->palPalEntry[uVar3].peRed = local_20;
          pLVar4->palPalEntry[uVar3].peGreen = local_1c;
          pLVar4->palPalEntry[uVar3].peBlue = local_14;
          pLVar4->palPalEntry[uVar3].peFlags = '\0';
          local_20 = local_20 + ' ';
          if ((local_20 == '\0') && (local_1c = local_1c + ' ', local_1c == '\0')) {
            local_14 = local_14 + '@';
          }
        }
        local_c = CreatePalette(pLVar4);
        FUN_1000b9f0(pLVar4);
      }
    }
    else {
      pLVar4 = (LOGPALETTE *)FUN_1000ba10((uint)uVar3 * 4 + 8);
      if (pLVar4 != (LOGPALETTE *)0x0) {
        pLVar4->palNumEntries = uVar3;
        pLVar4->palVersion = 0x300;
        for (uVar1 = 0; uVar1 < uVar3; uVar1 = uVar1 + 1) {
          pLVar4->palPalEntry[uVar1].peRed = local_28[2];
          pLVar4->palPalEntry[uVar1].peGreen = local_28[1];
          pLVar4->palPalEntry[uVar1].peBlue = *local_28;
          pLVar4->palPalEntry[uVar1].peFlags = '\0';
          if (iVar2 == 0xc) {
            local_28 = local_28 + 3;
          }
          else {
            local_28 = local_28 + 4;
          }
        }
        local_c = CreatePalette(pLVar4);
        FUN_1000b9f0(pLVar4);
      }
    }
  }
  return local_c;
}

