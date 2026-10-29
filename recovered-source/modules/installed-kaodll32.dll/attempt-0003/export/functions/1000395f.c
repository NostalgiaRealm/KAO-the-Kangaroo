/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000395f FUN_1000395f
 * Signature and identifiers may be inferred. Body: 1000395f-10003be2
 * Decompiler message: 
 */

undefined4 __cdecl FUN_1000395f(undefined4 param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  int iVar2;
  ushort *_Format;
  uint local_324 [50];
  uint local_25c [150];
  
  FUN_1000aaf0((char *)local_324,99);
  _sprintf((char *)local_25c,s_Current_path_is__s_10015cf0,local_324);
  bVar1 = FUN_10002957(PTR_s_NOMOUSE_COM_100156d0);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    _sprintf((char *)local_324,s__s_file_found_in_current_path_OK_10015d30,
             PTR_s_NOMOUSE_COM_100156d0);
  }
  else {
    _sprintf((char *)local_324,s_ERROR____s_file_NOT_found_in_cur_10015d04,
             PTR_s_NOMOUSE_COM_100156d0);
  }
  FUN_1000b088(local_25c,local_324);
  bVar1 = FUN_10002957(PTR_s_NOMOUSE_SP_100156d4);
  if (CONCAT31(extraout_var_00,bVar1) == 0) {
    _sprintf((char *)local_324,s__s_file_found_in_current_path_OK_10015d80,PTR_s_NOMOUSE_SP_100156d4
            );
  }
  else {
    _sprintf((char *)local_324,s_ERROR____s_file_NOT_found_in_cur_10015d54,PTR_s_NOMOUSE_SP_100156d4
            );
  }
  FUN_1000b088(local_25c,local_324);
  bVar1 = FUN_10002957(PTR_s_NOMOUSE_PIF_100156d8);
  if (CONCAT31(extraout_var_01,bVar1) == 0) {
    _sprintf((char *)local_324,s__s_file_found_in_current_path_OK_10015dd0,
             PTR_s_NOMOUSE_PIF_100156d8);
  }
  else {
    _sprintf((char *)local_324,s_ERROR____s_file_NOT_found_in_cur_10015da4,
             PTR_s_NOMOUSE_PIF_100156d8);
  }
  FUN_1000b088(local_25c,local_324);
  FUN_1000b088(local_25c,(uint *)&DAT_10015df4);
  iVar2 = FUN_100037d5(0);
  _Format = FUN_100026ee((ushort *)&DAT_10015df8);
  _sprintf((char *)local_324,(char *)_Format,iVar2);
  FUN_1000b088(local_25c,local_324);
  FUN_1000b088(local_25c,(uint *)&DAT_10015e30);
  _sprintf((char *)local_324,s_The_integer_passed_to_this_funct_10015e34,param_1);
  FUN_1000b088(local_25c,local_324);
  FUN_1000b088(local_25c,(uint *)s_This_function_will_return_the_in_10015e60);
  FUN_1000b088(local_25c,(uint *)s_Make_sure_you_receive_the_correc_10015e90);
  FUN_1000b088(local_25c,(uint *)&DAT_10015ebc);
  FUN_1000b088(local_25c,(uint *)s_Make_sure_the_above_information_i_10015ec0);
  FUN_1000b088(local_25c,(uint *)s_before_you_start_calling_LASERLO_10015eec);
  MessageBoxA((HWND)0x0,(LPCSTR)local_25c,s_LASERLOCK_TestCall_10015f1c,0);
  return 0x3039;
}

