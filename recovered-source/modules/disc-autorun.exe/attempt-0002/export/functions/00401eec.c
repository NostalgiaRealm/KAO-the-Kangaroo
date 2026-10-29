/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00401eec FUN_00401eec
 * Signature and identifiers may be inferred. Body: 00401eec-00401f35
 * Decompiler message: 
 */

void FUN_00401eec(void)

{
  if (0 < (int)DAT_0047d484) {
    if ((int)DAT_0047d484 < 0xc) {
      DAT_0047d430 = 7;
    }
    else {
      *DAT_0047d488 = DAT_0047d484 | 2;
      FUN_00401cd8((int)(DAT_0047d488 + 1));
      DAT_0047d488 = (uint *)0x0;
      DAT_0047d484 = 0;
    }
  }
  return;
}

