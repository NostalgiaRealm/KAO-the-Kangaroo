/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10005ffd FUN_10005ffd
 * Signature and identifiers may be inferred. Body: 10005ffd-10006089
 * Decompiler message: 
 */

int * __cdecl FUN_10005ffd(int param_1,int param_2)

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
      if (_Size < DAT_1000991c || (int)_Size - (int)DAT_1000991c == 0) {
        FUN_10004a73(9);
        piVar1 = FUN_10004e7d(_Size);
        FUN_10004ad4(9);
        if (piVar1 != (int *)0x0) {
          _memset(piVar1,0,(size_t)_Size);
          return piVar1;
        }
      }
      piVar1 = HeapAlloc(DAT_1000ac3c,8,(SIZE_T)puVar3);
      if (piVar1 != (int *)0x0) {
        return piVar1;
      }
    }
    if (DAT_1000a5e8 == 0) {
      return (int *)0x0;
    }
    iVar2 = FUN_10004912(puVar3);
  } while (iVar2 != 0);
  return (int *)0x0;
}

