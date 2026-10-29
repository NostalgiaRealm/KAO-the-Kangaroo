/* Module: installed-rdx6f.dll; SHA256: 7989ea656d37fd74219d0748be1f907ab75fe35ac704f9a0e25fff634ad7669f
 * Function: 10001041 thunk_FUN_10005760
 * Signature and identifiers may be inferred. Body: 10001041-10001045
 * Decompiler message: 
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl thunk_FUN_10005760(int param_1,uint param_2)

{
  int iVar1;
  
  if ((&DAT_100de144)[param_1] == param_2) {
    return;
  }
  (&DAT_100de144)[param_1] = param_2;
  switch(param_1) {
  case 0:
    iVar1 = 2 - (uint)(param_2 != 0);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x10,iVar1);
    (**(code **)(*DAT_100bed48 + 0xa0))(DAT_100bed48,0,0x11,iVar1);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 1:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0xe,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 2:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x17,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 3:
    DAT_100de178 = DAT_100de178 + 1;
    if ((DAT_100de18c == 0) && (param_2 != 0)) {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,(&DAT_10031d34)[param_2 * 0x8d]);
      if (*(int *)(&DAT_10031d40 + param_2 * 0x234) == 1) {
        thunk_FUN_10005680(1);
        DAT_100de17c = DAT_100de17c + 1;
        return;
      }
    }
    else {
      (**(code **)(*DAT_100bed48 + 0x98))(DAT_100bed48,0,0);
    }
    thunk_FUN_10005680(0);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 4:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x16,param_2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 5:
    switch(param_2) {
    case 0:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,0);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,1);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,1);
      }
      thunk_FUN_10005760(8,0);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    case 1:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,2);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,2);
      break;
    case 2:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,5);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,6);
      if (DAT_100de160 != 0) {
        (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,1);
      }
      thunk_FUN_10005760(8,1);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    case 3:
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1b,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x13,1);
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x14,3);
      break;
    default:
      goto switchD_1000578b_caseD_6;
    }
    if (DAT_100de160 != 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,0);
    }
    thunk_FUN_10005760(8,2);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 7:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x1c,param_2 != 0 && DAT_100de158 != 1);
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 8:
    if (DAT_10025d2c != 0) {
      DAT_100de17c = DAT_100de17c + 1;
      _DAT_100de140 = (float)((float10)param_2 * (float10)1.9073486328125e-06 * (float10)16.0);
      return;
    }
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x2f,param_2);
    _DAT_100de140 = 0.0;
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,8,param_2 >> 1);
    DAT_100de18c = param_2 & 1;
    DAT_100de17c = DAT_100de17c + 1;
    return;
  case 0xf:
    if (DAT_10025e10 != 0) {
      (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,0x34,param_2);
      (**(code **)(*DAT_100bed48 + 0x58))
                (DAT_100bed48,0x38,(-(uint)(param_2 != 0) & 0xfffffffd) + 8);
      DAT_100de17c = DAT_100de17c + 1;
      return;
    }
    break;
  case 0x10:
    (**(code **)(*DAT_100bed48 + 0x58))(DAT_100bed48,3,(-(param_2 != 0) & 2U) + 1);
  }
switchD_1000578b_caseD_6:
  DAT_100de17c = DAT_100de17c + 1;
  return;
}

