/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 0042d294 FUN_0042d294
 * Signature and identifiers may be inferred. Body: 0042d294-0042d303
 * Decompiler message: 
 */

int FUN_0042d294(int *param_1)

{
  char cVar1;
  int iVar2;
  
  iVar2 = (**(code **)(*param_1 + 0x50))();
  if ((char)iVar2 != '\0') {
    param_1[0x26] = param_1[0xf];
    param_1[0x25] = param_1[0xe];
    return param_1[0xe];
  }
  if (param_1[0x24] != 0) {
    if (((char)param_1[0x23] == '\x02') || ((byte)(*(char *)(param_1[0x24] + 0x4b) - 1U) < 2)) {
      iVar2 = param_1[0xf];
      param_1[0x28] = iVar2;
    }
    else if (((char)param_1[0x23] == '\x01') ||
            (cVar1 = *(char *)(param_1[0x24] + 0x4b),
            iVar2 = CONCAT31((int3)((uint)param_1[0x24] >> 8),cVar1 + -5), (byte)(cVar1 - 3U) < 2))
    {
      iVar2 = param_1[0xe];
      param_1[0x27] = iVar2;
    }
  }
  return iVar2;
}

