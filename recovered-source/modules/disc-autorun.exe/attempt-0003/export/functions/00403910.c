/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00403910 FUN_00403910
 * Signature and identifiers may be inferred. Body: 00403910-0040395c
 * Decompiler message: 
 */

void FUN_00403910(void)

{
  ulonglong uVar1;
  uint uVar2;
  PVOID pvVar3;
  char *pcVar4;
  
  pcVar4 = s_Runtime_error_at_00000000_0047b02c + 0x10;
  uVar2 = DAT_0047d034;
  do {
    uVar1 = (ulonglong)uVar2;
    uVar2 = uVar2 / 10;
    *pcVar4 = (char)(uVar1 % 10) + '0';
    pcVar4 = pcVar4 + -1;
  } while (uVar2 != 0);
  pvVar3 = FUN_00404ee4(DAT_0047d03c);
  uVar2 = (int)DAT_0047d03c - (int)pvVar3;
  pcVar4 = s_Runtime_error_at_00000000_0047b02c + 0x1c;
  do {
    *pcVar4 = (&DAT_0047b054)[uVar2 & 0xf];
    pcVar4 = pcVar4 + -1;
    uVar2 = uVar2 >> 4;
  } while (uVar2 != 0);
  return;
}

