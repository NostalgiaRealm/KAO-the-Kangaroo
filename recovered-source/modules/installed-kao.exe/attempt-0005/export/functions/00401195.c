/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 00401195 reviewed_ilt_target_0040ebd0
 * Signature and identifiers may be inferred. Body: 00401195-00401199
 * Decompiler message: 
 */

void reviewed_ilt_target_0040ebd0(char *param_1)

{
  char cVar1;
  uint uVar2;
  char *pcVar3;
  
  uVar2 = 0xffffffff;
  pcVar3 = param_1;
  do {
    if (uVar2 == 0) break;
    uVar2 = uVar2 - 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar3 + 1;
  } while (cVar1 != '\0');
  if (0x10 < ~uVar2 - 1) {
    thunk_FUN_0042ec60(s_Enemy_name___s_exceeds_16_charac_004cdc48,param_1);
  }
  return;
}

