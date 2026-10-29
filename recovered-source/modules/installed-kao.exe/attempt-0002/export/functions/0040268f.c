/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 0040268f thunk_FUN_00453dd0
 * Signature and identifiers may be inferred. Body: 0040268f-00402693
 * Decompiler message: 
 */

void thunk_FUN_00453dd0(void)

{
  if (DAT_0055a924 == '\x01') {
    if (DAT_0055a920 <= (uint)(DAT_00557d3c - DAT_0055a91c)) {
      DAT_0055a918 = 0;
      DAT_0055a924 = 0;
      return;
    }
    DAT_0055a918 = 0xff - (uint)((DAT_00557d3c - DAT_0055a91c) * 0xff) / DAT_0055a920;
  }
  else if (DAT_0055a924 == '\x02') {
    if (DAT_0055a920 <= (uint)(DAT_00557d3c - DAT_0055a91c)) {
      DAT_0055a918 = 0xff;
      DAT_0055a924 = '\0';
      goto LAB_00453e6d;
    }
    DAT_0055a918 = (uint)((DAT_00557d3c - DAT_0055a91c) * 0xff) / DAT_0055a920;
  }
  if (DAT_0055a918 == 0) {
    return;
  }
LAB_00453e6d:
  (*DAT_005ccda8)(1,0);
  (*DAT_005ccda8)(2,8);
  (*DAT_005ccda8)(5,2);
  thunk_FUN_004938b0(0,0,0x280,0x1e0,DAT_0055a918 << 0x18 | DAT_0055a8f8 & 0xffffff,0,0,0,0x3f800000
                     ,0x3f800000);
  (*DAT_005ccda8)(1,1);
  (*DAT_005ccda8)(2,7);
  return;
}

