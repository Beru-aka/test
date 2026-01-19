include("/home/felix/Test_X3322/build/Desktop_Qt_6_9_0-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/Test_X3322-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE /home/felix/Test_X3322/build/Desktop_Qt_6_9_0-Debug/Test_X3322
    GENERATE_QT_CONF
)
