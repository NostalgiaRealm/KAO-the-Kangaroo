/* Module: disc-data-sound.dll; SHA256: b22b824af6d2f91898700721c20215380f233e795596535b01f4299832b74f5b
 * Function: 10003ea5 FUN_10003ea5
 * Signature and identifiers may be inferred. Body: 10003ea5-10003f31
 * Decompiler message: 
 */

int * __cdecl FUN_10003ea5(int param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  uint *_Size;
  uint *puVar3;
  
  _Size = (uint *)(param_1 * param_2);
  puVar3 = _Size;
  if (_Size < (uint *)0xffffffe1) {
    if (_Size == (uint *)0x0) {
      puVar3 = (uint *)0x1;
    }
    puVar3 = (uint *)((int)puVar3 + 0xfU & 0xfffffff0);
  }
  do {
    if (puVar3 < (uint *)0xffffffe1) {
      if (_Size < DAT_10007154 || (int)_Size - (int)DAT_10007154 == 0) {
        FUN_10002126(9);
        piVar1 = FUN_10002530(_Size);
        FUN_10002187(9);
        if (piVar1 != (int *)0x0) {
          _memset(piVar1,0,(size_t)_Size);
          return piVar1;
        }
      }
      piVar1 = HeapAlloc(DAT_10009570,8,(SIZE_T)puVar3);
      if (piVar1 != (int *)0x0) {
        return piVar1;
      }
    }
    if (DAT_10007e88 == 0) {
      return (int *)0x0;
    }
    iVar2 = FUN_10001fc5(puVar3);
  } while (iVar2 != 0);
  return (int *)0x0;
}

