/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 004062d0 FUN_004062d0
 * Signature and identifiers may be inferred. Body: 004062d0-00406312
 * Decompiler message: 
 */

LPVOID FUN_004062d0(void)

{
  LPVOID pvVar1;
  int in_FS_OFFSET;
  
  if (DAT_0047d4cc == '\0') {
    return *(LPVOID *)(*(int *)(in_FS_OFFSET + 0x2c) + _tls_index * 4);
  }
  pvVar1 = TlsGetValue(_tls_index);
  if (pvVar1 != (LPVOID)0x0) {
    return pvVar1;
  }
  FUN_00406280();
  pvVar1 = TlsGetValue(_tls_index);
  if (pvVar1 != (LPVOID)0x0) {
    return pvVar1;
  }
  return DAT_0047d4e0;
}

