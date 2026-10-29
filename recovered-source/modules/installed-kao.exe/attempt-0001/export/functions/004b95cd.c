/* Module: installed-kao.exe; SHA256: cd6b14349ed896ed8481aea2f903af8c5836fd9c69685ca8344d2607fa184754
 * Function: 004b95cd FUN_004b95cd
 * Signature and identifiers may be inferred. Body: 004b95cd-004b966d
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_004b95cd(FILE *param_1,int *param_2,uint param_3,uint param_4)

{
  undefined4 local_8;
  
  local_8 = 0;
  if ((param_3 == 4) ||
     (((1 < param_4 && (param_4 < 0x80000000)) && ((param_3 == 0 || (param_3 == 0x40)))))) {
    param_4 = param_4 & 0xfffffffe;
    FUN_004b9014(param_1);
    __freebuf(param_1);
    *(ushort *)&param_1->_flag = (ushort)param_1->_flag & 0xc2f3;
    if ((param_3 & 4) == 0) {
      if (param_2 == (int *)0x0) {
        param_2 = _malloc(param_4);
        if (param_2 == (int *)0x0) {
          _DAT_00647c74 = _DAT_00647c74 + 1;
          return 0xffffffff;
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
      param_4 = 2;
    }
    param_1->_cnt = 0;
    param_1->_bufsiz = param_4;
    param_1->_base = (char *)param_2;
    param_1->_ptr = (char *)param_2;
  }
  else {
    local_8 = 0xffffffff;
  }
  return local_8;
}

