/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0041de4c FUN_0041de4c
 * Signature and identifiers may be inferred. Body: 0041de4c-0041dead
 * Decompiler message: 
 */

void FUN_0041de4c(void)

{
  BYTE BVar1;
  int iVar2;
  undefined4 *puVar3;
  char *pcVar4;
  byte bVar5;
  
  bVar5 = 0;
  iVar2 = MulDiv(8,DAT_0047d654,0x48);
  DAT_0047b360 = -iVar2;
  if (PTR_DAT_0047cde8[8] != '\0') {
    BVar1 = FUN_0041de08();
    if (BVar1 == 0x80) {
      puVar3 = &DAT_0041deb0;
      pcVar4 = s_MS_Sans_Serif_0047b367;
      for (iVar2 = 4; iVar2 != 0; iVar2 = iVar2 + -1) {
        *(undefined4 *)pcVar4 = *puVar3;
        puVar3 = puVar3 + (uint)bVar5 * -2 + 1;
        pcVar4 = pcVar4 + ((uint)bVar5 * -2 + 1) * 4;
      }
      iVar2 = MulDiv(9,DAT_0047d654,0x48);
      DAT_0047b360 = -iVar2;
      DAT_0047b366 = 0x80;
    }
  }
  return;
}

