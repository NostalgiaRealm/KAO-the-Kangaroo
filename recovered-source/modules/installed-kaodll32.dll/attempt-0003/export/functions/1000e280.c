/* Module: installed-kaodll32.dll; SHA256: cc8d12584de4fbb28bb07cb264c0bfa91012a56df7362343275c04e6bcceba0e
 * Function: 1000e280 reviewed_initialized_callback_1000e280
 * Signature and identifiers may be inferred. Body: 1000e280-1000e2cb
 * Decompiler message: 
 */

void reviewed_initialized_callback_1000e280(int param_1,float *param_2,char *param_3)

{
  _CRT_FLOAT _Stack_c;
  _CRT_FLOAT _Stack_8;
  float fStack_4;
  
  if (param_1 != 0) {
    FID_conflict___atodbl(&_Stack_8,param_3);
    *param_2 = _Stack_8.f;
    param_2[1] = fStack_4;
    return;
  }
  FID_conflict___atodbl(&_Stack_c,param_3);
  *param_2 = _Stack_c.f;
  return;
}

