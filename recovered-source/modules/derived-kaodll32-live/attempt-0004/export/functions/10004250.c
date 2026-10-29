/* Module: derived-kaodll32-live; SHA256: 92d86539b13d652aad8cee46973008d7715f5e852010a7c49cef78aa1f2e7ece
 * Function: 10004250 FUN_10004250
 * Signature and identifiers may be inferred. Body: 10004250-1000431e
 * Decompiler message: 
 */

void __cdecl FUN_10004250(int param_1)

{
  ushort uVar1;
  DWORD DVar2;
  undefined1 local_1c;
  undefined1 uStack_1b;
  undefined1 local_14;
  undefined1 local_10;
  undefined1 local_c;
  
  DVar2 = GetTickCount();
  local_1c = (char)DVar2;
  *(char *)(param_1 + 0x14) = local_1c + 'C';
  uStack_1b = (char)(DVar2 >> 8);
  *(char *)(param_1 + 0x13) = uStack_1b + '\x17';
  *(char *)(param_1 + 0x12) = (char)(DVar2 >> 0x10) + 'F';
  local_10 = *(byte *)(param_1 + 0x14);
  local_c = *(byte *)(param_1 + 0x13);
  *(undefined1 *)(param_1 + 0x11) = 0x90;
  for (uVar1 = 0; uVar1 < 0xc; uVar1 = uVar1 + 1) {
    local_10 = local_10 >> 1 | local_10 << 7;
    local_14 = ((local_14 >> 1 | local_14 << 7) ^ 0x12) + local_10 ^ local_c;
    local_c = local_c - 1;
    *(byte *)(uVar1 + 0x15 + param_1) = local_14;
  }
  return;
}

