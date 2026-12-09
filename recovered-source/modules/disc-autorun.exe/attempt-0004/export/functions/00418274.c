/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00418274 FUN_00418274
 * Signature and identifiers may be inferred. Body: 00418274-0041830f
 * Decompiler message: 
 */

void FUN_00418274(void)

{
  DWORD DVar1;
  int *piVar2;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_118;
  undefined1 *puStack_114;
  undefined1 *puStack_110;
  undefined4 *local_108;
  CHAR local_104 [256];
  
  puStack_110 = &stack0xfffffffc;
  local_108 = (undefined4 *)0x0;
  puStack_114 = &LAB_00418310;
  uStack_118 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_118;
  DVar1 = GetLastError();
  if (DVar1 != 0) {
    DVar1 = FormatMessageA(0x1000,(LPCVOID)0x0,DVar1,0x400,local_104,0x100,(va_list *)0x0);
    if (DVar1 != 0) {
      FUN_00403d18((int *)&local_108,local_104,0x100);
      piVar2 = FUN_0040b074((int *)&DAT_0040e12c,'\x01',local_108);
      FUN_0040359c(piVar2);
      goto LAB_004182f7;
    }
  }
  FUN_00418220();
LAB_004182f7:
  *in_FS_OFFSET = uStack_118;
  puStack_110 = &LAB_00418317;
  puStack_114 = (undefined1 *)0x41830f;
  FUN_00403ae8((int *)&local_108);
  return;
}

