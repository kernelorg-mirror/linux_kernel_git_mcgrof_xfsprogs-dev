AC_DEFUN([AC_PACKAGE_NEED_LIBINI_CONFIG_H],
  [ AC_CHECK_HEADERS([ini_configobj.h])
    if test $ac_cv_header_ini_configobj_h = no ; then
	AC_CHECK_HEADERS(ini_configobj.h,, [
	echo 'FATAL ERROR: could not find a valid libini_config header.'
	echo 'Install the libini_config development package.'
	exit 1])
    fi
  ])

AC_DEFUN([AC_PACKAGE_NEED_INICONFIGGETSTAT],
  [ AC_CHECK_LIB(ini_config, ini_config_get_stat,,[
	echo
	echo 'FATAL ERROR: could not find a valid libini_config library.'
	exit 1
    ])
  ])

dnl this package seems to require an extra define, perhaps due to the
dnl naming convention of the library
AC_DEFUN([AC_PACKAGE_SET_LIBINICONFIG],
[
  if test $ac_cv_lib_ini_config_ini_config_get_stat = yes; then
    libiniconfig='-lini_config -lbasicobjects -lref_array -lcollection'
  else
    echo 'FATAL ERROR: could not find ini_config_get_stat defined.'
    exit 1
  fi
  AC_SUBST([libiniconfig])
])
