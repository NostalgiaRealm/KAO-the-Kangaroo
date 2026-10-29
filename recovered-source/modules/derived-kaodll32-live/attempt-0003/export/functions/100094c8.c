/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 100094c8 FUN_100094c8
 * Signature and identifiers may be inferred. Body: 100094c8-100094f5;100094fb-1000961f
 * Decompiler message: 
 */

int FUN_100094c8(void)

{
  undefined *puVar1;
  ushort *_Format;
  byte bVar2;
  int iVar3;
  int local_24;
  byte local_20;
  int local_1c;
  byte local_14;
  
  if (DAT_1001592c == 0) {
    puVar1 = FUN_100093a1();
    local_24 = 0x15;
    local_14 = 0;
    for (local_20 = 6; local_20 != 0; local_20 = local_20 - 1) {
      bVar2 = puVar1[local_24] ^ puVar1[0x13] - 0x17 ^ puVar1[0x14] + 0xbd ^ puVar1[0x12] + 0xba;
      local_14 = local_14 ^ (bVar2 >> (local_20 & 7) | bVar2 << 8 - (local_20 & 7));
      local_24 = local_24 + 2;
    }
    local_1c = (uint)local_14 * 3;
    if (local_1c == 0) {
      local_1c = 6;
    }
    if (DAT_1001572c == 1) {
      local_1c = 6;
    }
    if ((DAT_10015758 != 0) && (DAT_10015934 == 1)) {
      local_1c = 6;
    }
    iVar3 = local_1c;
    _Format = FUN_100026ee((ushort *)s_EnCd_F_C3___i__1001652c);
    _sprintf(s_F_SP__0__10017e38,(char *)_Format,iVar3);
    FUN_10003483((uint *)s_F_SP__0__10017e38);
  }
  else if (DAT_10015930 == 0) {
    local_1c = (*DAT_1001bf04)();
  }
  else {
    local_1c = 0;
  }
  return local_1c;
}

