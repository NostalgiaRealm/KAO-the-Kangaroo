/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000dba0 FUN_1000dba0
 * Signature and identifiers may be inferred. Body: 1000dba0-1000dbe2
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_1000dba0(uint param_1)

{
  undefined4 *puVar1;
  
  if ((param_1 < DAT_1001cf10) &&
     (puVar1 = (undefined4 *)
               (*(int *)((int)&DAT_1001cf20 + ((int)(param_1 & 0xffffffe7) >> 3)) +
               (param_1 & 0x1f) * 8), (*(byte *)(puVar1 + 1) & 1) != 0)) {
    return *puVar1;
  }
  _DAT_10016b60 = 9;
  DAT_10016b64 = 0;
  return 0xffffffff;
}

