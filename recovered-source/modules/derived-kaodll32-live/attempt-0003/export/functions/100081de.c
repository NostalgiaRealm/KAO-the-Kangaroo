/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100081de FUN_100081de
 * Signature and identifiers may be inferred. Body: 100081de-100082f4
 * Decompiler message: 
 */

undefined4 FUN_100081de(void)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int local_c;
  int local_8;
  
  for (local_c = 0; (&DAT_100157c8)[local_c] != 0; local_c = local_c + 1) {
  }
  uVar3 = (uint)*(ushort *)(&DAT_100157c6 + local_c * 2);
  FUN_10007cab(uVar3 + 0x898);
  local_8 = uVar3 + 0x898;
  while( true ) {
    if (local_8 <= (int)(uVar3 + 2000)) {
      return 0;
    }
    sVar1 = FUN_100073c2();
    if (sVar1 != 0 || DAT_100158d0 != '\0') {
      return 1;
    }
    iVar2 = FUN_10007fde(local_8,0x28);
    if (iVar2 == 2) {
      FUN_10003483((uint *)s___ASRSQCmdNotSupported__100162d4);
      DAT_10015788 = 1;
      DAT_1001578c = 1;
      return 1;
    }
    if (iVar2 == 1) break;
    local_8 = local_8 + -10;
  }
  FUN_10003483((uint *)s___ASSubQNAOnRead__100162ec);
  DAT_1001578c = 1;
  return 0;
}

