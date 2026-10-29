/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 100037d5 FUN_100037d5
 * Signature and identifiers may be inferred. Body: 100037d5-1000395e
 * Decompiler message: 
 */

int __cdecl FUN_100037d5(int param_1)

{
  ushort uVar1;
  uint *puVar2;
  undefined2 extraout_var;
  ushort *_Format;
  int iVar3;
  int local_114;
  int local_110;
  char local_10c [260];
  int local_8;
  
  local_8 = 0;
  if (DAT_1001592c == 0) {
    if ((param_1 == 0x132) || (DAT_10015738 != 0)) {
      local_10c[0] = '\0';
      local_114 = -1;
      if (param_1 == 0x132) {
        puVar2 = (uint *)FUN_100026ee((ushort *)&DAT_10015cd0);
        FUN_1000b080((uint *)local_10c,puVar2);
        local_114 = _lopen(local_10c,0);
        if (local_114 == -1) {
          return 0;
        }
      }
      if ((local_10c[0] == '\0') && (local_114 == -1)) {
        GetModuleFileNameA(DAT_10017f1c,local_10c,0x104);
        local_114 = _lopen(local_10c,0);
        if (local_114 == -1) {
          return 0;
        }
      }
      uVar1 = FUN_10003639(local_114);
      local_8 = FUN_1000a800();
      local_110 = CONCAT22(extraout_var,uVar1);
      if (local_8 != 0) {
        local_110 = local_8;
      }
      iVar3 = local_110;
      _Format = FUN_100026ee((ushort *)&DAT_10015ce0);
      _sprintf(&DAT_10017e38,(char *)_Format,iVar3);
      FUN_10003483((uint *)&DAT_10017e38);
    }
    else {
      local_110 = 0;
    }
  }
  else {
    local_110 = (*DAT_1001ab94)(param_1);
  }
  return local_110;
}

