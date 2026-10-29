/* Module: disc-autorun.exe; SHA256: 63077238a79118f368ba35413b7cc27a46b51e73bf6f460da582b98cb089b7ba
 * Function: 00402640 FUN_00402640
 * Signature and identifiers may be inferred. Body: 00402640-004026f0;004026f8-00402700
 * Decompiler message: 
 */

undefined4 FUN_00402640(undefined4 *param_1,uint param_2)

{
  char cVar1;
  undefined4 uVar2;
  uint *puVar3;
  uint uVar4;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_20;
  
  if ((DAT_0047d42c == '\0') && (cVar1 = FUN_00401a70(), cVar1 == '\0')) {
    return 0;
  }
  uStack_20 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_20;
  if (DAT_0047d045 != '\0') {
    EnterCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  uVar2 = FUN_00402470((int)param_1,param_2);
  if ((char)uVar2 == '\0') {
    puVar3 = FUN_00402144(param_2);
    uVar4 = (param_1[-1] & 0x7ffffffc) - 4;
    if ((int)param_2 < (int)uVar4) {
      uVar4 = param_2;
    }
    if (puVar3 != (uint *)0x0) {
      FUN_00402844(param_1,puVar3,uVar4);
      FUN_004022cc((int)param_1);
    }
  }
  uVar2 = 0;
  *in_FS_OFFSET = uStack_20;
  if (DAT_0047d045 != '\0') {
    uStack_20 = 0x4026f0;
    LeaveCriticalSection((LPCRITICAL_SECTION)&DAT_0047d434);
  }
  return uVar2;
}

