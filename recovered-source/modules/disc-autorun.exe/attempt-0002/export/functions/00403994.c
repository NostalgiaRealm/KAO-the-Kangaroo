/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403994 FUN_00403994
 * Signature and identifiers may be inferred. Body: 00403994-00403a86
 * Decompiler message: 
 */

void FUN_00403994(void)

{
  code *pcVar1;
  undefined *puVar2;
  undefined1 *extraout_ECX;
  int iVar3;
  undefined4 extraout_EDX;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte bVar6;
  
  bVar6 = 0;
  pcVar1 = DAT_0047d038;
  if (DAT_0047d4c4 == 0) {
    while (DAT_0047d038 = pcVar1, pcVar1 != (code *)0x0) {
      DAT_0047d038 = (code *)0x0;
      (*pcVar1)();
      pcVar1 = DAT_0047d038;
    }
  }
  if (DAT_0047d03c != 0) {
    FUN_00403910();
    if (DAT_0047d044 == '\0') {
      if (DAT_0047b010 == '\0') {
        MessageBoxA((HWND)0x0,s_Runtime_error_at_00000000_0047b02c,s_Error_0047b04c,0);
      }
    }
    else {
      puVar2 = (undefined *)FUN_00405b6c(&DAT_0047d218,s_Runtime_error_at_00000000_0047b02c);
      FUN_00405aef(puVar2);
    }
    DAT_0047d03c = 0;
  }
  while( true ) {
    if ((DAT_0047d4c4 == 2) && (DAT_0047d034 == 0)) {
      DAT_0047d4ac = 0;
    }
    FUN_004037e4();
    if (((DAT_0047d4c4 < 2) || (DAT_0047d034 != 0)) && (DAT_0047d4b0 != (undefined4 *)0x0)) {
      FUN_004053ec(DAT_0047d4b0,extraout_EDX,extraout_ECX);
      if ((HMODULE)DAT_0047d4b0[4] != (HMODULE)DAT_0047d4b0[1]) {
        FreeLibrary((HMODULE)DAT_0047d4b0[4]);
      }
    }
    FUN_004037bc();
    if (DAT_0047d4c4 == 1) {
      (*DAT_0047d4c8)();
    }
    if (DAT_0047d4c4 != 0) {
      FUN_00403960();
    }
    if (DAT_0047d4a0 == (undefined4 *)0x0) break;
    puVar4 = DAT_0047d4a0;
    puVar5 = &DAT_0047d4a0;
    for (iVar3 = 0xb; iVar3 != 0; iVar3 = iVar3 + -1) {
      *puVar5 = *puVar4;
      puVar4 = puVar4 + (uint)bVar6 * -2 + 1;
      puVar5 = puVar5 + (uint)bVar6 * -2 + 1;
    }
  }
                    /* WARNING: Subroutine does not return */
  ExitProcess(DAT_0047d034);
}

