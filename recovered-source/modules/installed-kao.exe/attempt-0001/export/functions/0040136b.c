/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040136b thunk_FUN_004aea00
 * Signature and identifiers may be inferred. Body: 0040136b-0040136f
 * Decompiler message: 
 */

void thunk_FUN_004aea00(void)

{
  char cVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  char *pcVar10;
  char *pcVar11;
  
  if ((DAT_00557d40 == 0) && (iVar7 = thunk_FUN_004b1580(), uVar8 = DAT_006473c4, iVar7 == 0)) {
    if ((DAT_0055a77f == '\0') || (DAT_0055a6b0 != 0xcb)) {
      bVar2 = false;
    }
    else {
      bVar2 = true;
    }
    if ((DAT_0055a781 == '\0') || (DAT_0055a6b0 != 0xcd)) {
      bVar3 = false;
    }
    else {
      bVar3 = true;
    }
    if ((DAT_0055a77c == '\0') || (DAT_0055a6b0 != 200)) {
      bVar4 = false;
    }
    else {
      bVar4 = true;
    }
    if ((DAT_0055a784 == '\0') || (DAT_0055a6b0 != 0xd0)) {
      bVar5 = false;
    }
    else {
      bVar5 = true;
    }
    if ((bVar2) && ((&DAT_00645264)[(uint)(byte)(&DAT_004dfe44)[DAT_006473c4 * 4] * 0x44] != 0)) {
      DAT_006473c4 = (uint)(byte)(&DAT_004dfe44)[DAT_006473c4 * 4];
    }
    if ((bVar3) && ((&DAT_00645264)[(uint)(byte)(&DAT_004dfe45)[DAT_006473c4 * 4] * 0x44] != 0)) {
      DAT_006473c4 = (uint)(byte)(&DAT_004dfe45)[DAT_006473c4 * 4];
    }
    if ((bVar4) && ((&DAT_00645264)[(uint)(byte)(&DAT_004dfe46)[DAT_006473c4 * 4] * 0x44] != 0)) {
      DAT_006473c4 = (uint)(byte)(&DAT_004dfe46)[DAT_006473c4 * 4];
    }
    if ((bVar5) && ((&DAT_00645264)[(uint)(byte)(&DAT_004dfe47)[DAT_006473c4 * 4] * 0x44] != 0)) {
      DAT_006473c4 = (uint)(byte)(&DAT_004dfe47)[DAT_006473c4 * 4];
    }
    if (uVar8 != DAT_006473c4) {
      DAT_006473d0 = 1;
      thunk_FUN_0049e620(DAT_004d5d9c,0,0,0,0,0);
    }
    iVar7 = thunk_FUN_004588f0();
    if (iVar7 != 0) {
      thunk_FUN_0049e620(DAT_004d5d98,0,0,0,0,0);
      DAT_0055819c = DAT_006473c4;
      uVar8 = 0xffffffff;
      DAT_0055a6b0 = 0;
      DAT_00557d38 = 1;
      DAT_005581ac = 0;
      pcVar10 = (char *)(&DAT_00557760)[DAT_006473c4];
      do {
        pcVar11 = pcVar10;
        if (uVar8 == 0) break;
        uVar8 = uVar8 - 1;
        pcVar11 = pcVar10 + 1;
        cVar1 = *pcVar10;
        pcVar10 = pcVar11;
      } while (cVar1 != '\0');
      uVar8 = ~uVar8;
      pcVar10 = pcVar11 + -uVar8;
      pcVar11 = (char *)&DAT_00557cd4;
      for (uVar9 = uVar8 >> 2; uVar6 = DAT_00632cb4, uVar9 != 0; uVar9 = uVar9 - 1) {
        *(undefined4 *)pcVar11 = *(undefined4 *)pcVar10;
        pcVar10 = pcVar10 + 4;
        pcVar11 = pcVar11 + 4;
      }
      for (uVar8 = uVar8 & 3; uVar8 != 0; uVar8 = uVar8 - 1) {
        *pcVar11 = *pcVar10;
        pcVar10 = pcVar10 + 1;
        pcVar11 = pcVar11 + 1;
      }
      DAT_006473cc = 0;
      if ((uVar6 & 4) != 0) {
        thunk_FUN_004a4dc0();
        DAT_00632cb4 = DAT_00632cb4 & 0xfffffffb;
        thunk_FUN_0049fe00();
      }
    }
    DAT_0055a6b0 = 0;
  }
  return;
}

