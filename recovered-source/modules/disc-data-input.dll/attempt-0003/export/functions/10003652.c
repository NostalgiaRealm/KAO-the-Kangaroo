/* Module: disc-data-input.dll; SHA256: 62d2492546003307f47479f5f502a9a66a2e37ea90146d6ee69c7d40af8d3be0
 * Function: 10003652 FUN_10003652
 * Signature and identifiers may be inferred. Body: 10003652-10003700
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 __cdecl FUN_10003652(FILE *param_1,int *param_2,uint param_3,uint param_4)

{
  uint _Size;
  undefined4 local_8;
  
  local_8 = 0;
  if ((param_3 != 4) &&
     (((param_4 < 2 || (0x7fffffff < param_4)) || ((param_3 != 0 && (param_3 != 0x40)))))) {
    return 0xffffffff;
  }
  _Size = param_4 & 0xfffffffe;
  FUN_100037bd((uint)param_1);
  FUN_1000350d((int *)param_1);
  __freebuf(param_1);
  *(ushort *)&param_1->_flag = (ushort)param_1->_flag & 0xc2f3;
  if ((param_3 & 4) == 0) {
    if (param_2 == (int *)0x0) {
      param_2 = _malloc(_Size);
      if (param_2 == (int *)0x0) {
        _DAT_1000a580 = _DAT_1000a580 + 1;
        local_8 = 0xffffffff;
        goto LAB_100036f2;
      }
      *(ushort *)&param_1->_flag = (ushort)param_1->_flag | 0x408;
    }
    else {
      param_1->_flag = param_1->_flag | 0x500;
    }
  }
  else {
    param_1->_flag = param_1->_flag | 4;
    param_2 = &param_1->_charbuf;
    _Size = 2;
  }
  param_1->_cnt = 0;
  param_1->_bufsiz = _Size;
  param_1->_base = (char *)param_2;
  param_1->_ptr = (char *)param_2;
LAB_100036f2:
  FUN_1000380f((uint)param_1);
  return local_8;
}

