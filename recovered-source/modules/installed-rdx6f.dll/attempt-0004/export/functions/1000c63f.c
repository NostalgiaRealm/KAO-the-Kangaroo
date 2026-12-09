/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 1000c63f FUN_1000c63f
 * Signature and identifiers may be inferred. Body: 1000c63f-1000c6d2;1000c6e1-1000c75b;1000c76a-1000c77b
 * Decompiler message: 
 */

int * __cdecl FUN_1000c63f(int param_1,int param_2)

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
  pcStack_10 = explicit_callback_body_1000a174;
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
      if (DAT_100e069c == 3) {
        if (puVar2 <= DAT_100e0688) {
          FUN_10009fed(9);
          local_8 = 0;
          local_24 = FUN_10008b60(puVar2);
          local_8 = 0xffffffff;
          FUN_1000c6d8();
          _Size = puVar2;
          if (local_24 == (int *)0x0) goto LAB_1000c72c;
LAB_1000c71b:
          _memset(local_24,0,(size_t)_Size);
        }
LAB_1000c727:
        if (local_24 != (int *)0x0) {
          ExceptionList = local_14;
          return local_24;
        }
      }
      else {
        if ((DAT_100e069c != 2) || (DAT_10020904 < puVar3)) goto LAB_1000c727;
        FUN_10009fed(9);
        local_8 = 1;
        local_24 = FUN_10009a25((uint)puVar3 >> 4);
        local_8 = 0xffffffff;
        FUN_1000c761();
        _Size = puVar3;
        if (local_24 != (int *)0x0) goto LAB_1000c71b;
      }
LAB_1000c72c:
      local_24 = HeapAlloc(DAT_100e068c,8,(SIZE_T)puVar3);
    }
    if (local_24 != (int *)0x0) {
      ExceptionList = local_14;
      return local_24;
    }
    if (DAT_100deb60 == 0) {
      ExceptionList = local_14;
      return (int *)0x0;
    }
    iVar1 = FUN_1000845d(puVar3);
    if (iVar1 == 0) {
      ExceptionList = local_14;
      return (int *)0x0;
    }
  } while( true );
}

