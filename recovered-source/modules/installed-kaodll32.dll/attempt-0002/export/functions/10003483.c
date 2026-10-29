/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 10003483 FUN_10003483
 * Signature and identifiers may be inferred. Body: 10003483-100035d6
 * Decompiler message: 
 */

void FUN_10003483(uint *param_1)

{
  char *pcVar1;
  uint _FileHandle;
  uint unaff_EDI;
  undefined8 uVar2;
  int local_ac;
  int local_a4;
  uint local_9c [38];
  
  pcVar1 = FUN_1000ac90(param_1);
  if (pcVar1 != (char *)0x0) {
    if (DAT_100158f8 != 0) {
      _sprintf((char *)local_9c,s__s_10015ca4,param_1);
      DAT_100158fc = DAT_100158fc + 1;
      uVar2 = FUN_1000b9b0(DAT_100158fc,0x20);
      pcVar1 = FUN_1000ac90(local_9c);
      local_a4 = (int)((ulonglong)uVar2 >> 0x20);
      TextOutA(DAT_100183dc,2,local_a4 * 0xf,(LPCSTR)local_9c,(int)pcVar1);
      uVar2 = FUN_1000b9b0(DAT_100158fc + 1,0x20);
      local_ac = (int)((ulonglong)uVar2 >> 0x20);
      TextOutA(DAT_100183dc,2,local_ac * 0xf,s_____END____10015cb4,10);
    }
    if (DAT_100158f4 != 0) {
      _FileHandle = FUN_1000b570(PTR_s_C__DEBUG_SP_100158ec,0x8002,unaff_EDI);
      if (_FileHandle != 0xffffffff) {
        FUN_1000b4b0(_FileHandle,0,2);
        pcVar1 = FUN_1000ac90(param_1);
        FUN_1000b280(_FileHandle,(char *)param_1,(uint)pcVar1);
        __close(_FileHandle);
      }
    }
  }
  return;
}

