/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 100031d4 FUN_100031d4
 * Signature and identifiers may be inferred. Body: 100031d4-100032f5
 * Decompiler message: 
 */

int __cdecl FUN_100031d4(LPCSTR param_1)

{
  ushort uVar1;
  LONG LVar2;
  UINT UVar3;
  undefined1 local_a08 [2548];
  int local_14;
  LONG local_10;
  int local_c;
  HFILE local_8;
  
  local_10 = 0x1385800;
  local_c = 0;
  local_8 = _lopen(param_1,0x10);
  if (local_8 == -1) {
    local_c = 1;
  }
  else {
    _llseek(local_8,0,0);
    _lread(local_8,local_a08,0x800);
    uVar1 = FUN_10003171((int)local_a08);
    local_c = local_c + (uint)uVar1;
    LVar2 = _llseek(local_8,local_10,0);
    if (LVar2 == local_10) {
      for (local_14 = 0; local_14 < 5; local_14 = local_14 + 1) {
        UVar3 = _lread(local_8,local_a08,0x800);
        if (UVar3 != 0x800) {
          _lclose(local_8);
          return 1;
        }
        uVar1 = FUN_10003171((int)local_a08);
        local_c = local_c + (uint)uVar1;
      }
      _lclose(local_8);
    }
    else {
      _lclose(local_8);
      local_c = 1;
    }
  }
  return local_c;
}

