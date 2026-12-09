/* Module: disc-data-rdx6f.dll; SHA256: 26f24eb4ed538df4532893a50720fc3c7fe3d3eced6f4c6703a45a84fe19f35f
 * Function: 1000c5cf FUN_1000c5cf
 * Signature and identifiers may be inferred. Body: 1000c5cf-1000c662;1000c671-1000c6eb;1000c6fa-1000c70b
 * Decompiler message: 
 */

int * __cdecl FUN_1000c5cf(int param_1,int param_2)

{
  int iVar1;
  uint *puVar2;
  uint *puVar3;
  uint *_Size;
  int *local_24;
  void *local_14;
  code *pcStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &DAT_10019d10;
  pcStack_10 = explicit_callback_body_1000a104;
  local_14 = ExceptionList;
  puVar2 = (uint *)(param_1 * param_2);
  puVar3 = puVar2;
  ExceptionList = &local_14;
  if (puVar2 < (uint *)0xffffffe1) {
    if (puVar2 == (uint *)0x0) {
      puVar3 = (uint *)0x1;
    }
    puVar3 = (uint *)((int)puVar3 + 0xfU & 0xfffffff0);
    ExceptionList = &local_14;
  }
  do {
    local_24 = (int *)0x0;
    if (puVar3 < (uint *)0xffffffe1) {
      if (DAT_100e06bc == 3) {
        if (puVar2 <= DAT_100e06a8) {
          FUN_10009f7d(9);
          local_8 = 0;
          local_24 = FUN_10008af0(puVar2);
          local_8 = 0xffffffff;
          FUN_1000c668();
          _Size = puVar2;
          if (local_24 == (int *)0x0) goto LAB_1000c6bc;
LAB_1000c6ab:
          _memset(local_24,0,(size_t)_Size);
        }
LAB_1000c6b7:
        if (local_24 != (int *)0x0) {
          ExceptionList = local_14;
          return local_24;
        }
      }
      else {
        if ((DAT_100e06bc != 2) || (DAT_10020904 < puVar3)) goto LAB_1000c6b7;
        FUN_10009f7d(9);
        local_8 = 1;
        local_24 = FUN_100099b5((uint)puVar3 >> 4);
        local_8 = 0xffffffff;
        FUN_1000c6f1();
        _Size = puVar3;
        if (local_24 != (int *)0x0) goto LAB_1000c6ab;
      }
LAB_1000c6bc:
      local_24 = HeapAlloc(DAT_100e06ac,8,(SIZE_T)puVar3);
    }
    if (local_24 != (int *)0x0) {
      ExceptionList = local_14;
      return local_24;
    }
    if (DAT_100deb68 == 0) {
      ExceptionList = local_14;
      return (int *)0x0;
    }
    iVar1 = FUN_100083ed(puVar3);
    if (iVar1 == 0) {
      ExceptionList = local_14;
      return (int *)0x0;
    }
  } while( true );
}

