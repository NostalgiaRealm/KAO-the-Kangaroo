/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004bf129 FUN_004bf129
 * Signature and identifiers may be inferred. Body: 004bf129-004bf1d9
 * Decompiler message: 
 */

void * FUN_004bf129(int param_1,int param_2)

{
  size_t _Size;
  void *pvVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  
  uVar3 = param_1 * param_2;
  uVar4 = uVar3;
  if (uVar3 < 0xffffffe1) {
    if (uVar3 == 0) {
      uVar4 = 1;
    }
    uVar4 = uVar4 + 0xf & 0xfffffff0;
  }
  do {
    if (uVar4 < 0xffffffe1) {
      if (DAT_00648128 == 3) {
        if (uVar3 <= DAT_00648114) {
          pvVar1 = (void *)FUN_004ba7f3(uVar3);
          _Size = uVar3;
joined_r0x004bf192:
          if (pvVar1 != (void *)0x0) {
            _memset(pvVar1,0,_Size);
            return pvVar1;
          }
        }
      }
      else if ((DAT_00648128 == 2) && (uVar4 <= DAT_004e2eac)) {
        pvVar1 = (void *)FUN_004bb6b8(uVar4 >> 4);
        _Size = uVar4;
        goto joined_r0x004bf192;
      }
      pvVar1 = (void *)CallDLL(DAT_00648118,8,uVar4);
      if (pvVar1 != (void *)0x0) {
        return pvVar1;
      }
    }
    if (DAT_00647cb4 == 0) {
      return (void *)0x0;
    }
    iVar2 = FUN_004ba0f0(uVar4);
    if (iVar2 == 0) {
      return (void *)0x0;
    }
  } while( true );
}

