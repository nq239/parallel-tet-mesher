#include <iostream>
#include <climits>
#include<algorithm>
#include "mpi.h"
#include "TopTools_IndexedMapOfShape.hxx"
#include "TopoDS.hxx"
#include "TopoDS_Face.hxx"
#include "TopoDS_Shape.hxx"
#include "GProp_GProps.hxx"
#include "BRepGProp.hxx"
#include "3DNgmesher.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <cinttypes> // 为了使用PRIu64宏
#include <omp.h>
#include <cstdio>

using namespace std;

namespace nglib {
#include <nglib.h>
}
void print_help() {
    cerr << "参数输入帮助" << endl <<
         "-o : 输出文件目录 默认为./output" << endl <<
         "-i : 输入模型文件路径（必填）" << endl <<
         "-maxh : 网格最大值 默认为1000.0" << endl <<
         "-minh : 网格最小值 默认为10.0" << endl <<
         "-h --help : 参数输入帮助" << endl<<
            "-fmt  : 输入格式（支持step,stp,stl,geo,其余格式一律当面网格处理）" << endl;
}
int main(int argc, char **argv) {

    using namespace nglib;

    int id;
    int p = 1;
    MPI_Init(nullptr, nullptr);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &p);

    // if(id == 0) cout << "MPI:" << p << endl;
    if(id==0) std::cout << "OpenMP 线程数: " << omp_get_max_threads() << std::endl;
    Ng_Init();

    Ng_Mesh *occ_mesh;
    Ng_STL_Geometry *stl_geom;

//Parameters
    string OUTPUT_PATH = "./output/";
    string INPUT_PATH;
    int flag = 1;

    double maxh = 1000.0,minh = 10.0,grading;
//

    if(argc <= 1) {
        print_help();
        MPI_Finalize();
        return 1;
    }

    for(int i = 1; i < argc; i++) {
        if(!strcmp(argv[i],"-o")) {
            if(argv[i+1] != NULL) OUTPUT_PATH = argv[i+1];
            else {
                print_help();
                MPI_Finalize();
                return 1;
            }
        }
        else if(!strcmp(argv[i],"-i")) {
            if(argv[i+1] != NULL) INPUT_PATH = argv[i+1];
            else {
                print_help();
                MPI_Finalize();
                return 1;
            }
        }
        else if(!strcmp(argv[i],"-fmt")) {
            string fmt ;
            if(argv[i+1] != NULL) fmt = argv[i+1];
            else {
                print_help();
                MPI_Finalize();
                return 1;
            }
            if(fmt=="STEP"||fmt=="step"||fmt=="stp"){
                flag =1;
            }else if (fmt=="stl"){
                flag =3;
            }
            else if (fmt=="geo"){
                flag =2;
            }
        }
        else if(!strcmp(argv[i],"--maxh")) {
            if(argv[i+1] != NULL) maxh = atof(argv[i+1]);
            else {
                print_help();
                MPI_Finalize();
                return 1;
            }
        }
        else if(!strcmp(argv[i],"--minh")) {
            if(argv[i+1] != NULL) minh = atof(argv[i+1]);
            else {
                print_help();
                MPI_Finalize();
                return 1;
            }
        }
        else if(!strcmp(argv[i],"-h") || !strcmp(argv[i],"--help")) {
            print_help();
            MPI_Finalize();
            return 1;
        }
        else if(!strcmp(argv[i],"--grading")) {
            if(argv[i+1] != NULL) grading = atof(argv[i+1]);
            else {
                print_help();
                MPI_Finalize();
                return 1;
            }

        }
    }
    if (INPUT_PATH.empty()) {
        if (id == 0) {
            cerr << "请使用 -i 指定输入模型文件。" << endl;
        }
        MPI_Finalize();
        return 1;
    }

    string savepvname = OUTPUT_PATH + "test_occ/test_occ.vol";

    if(id == 0) {

        cerr << "========参数========" << endl <<
             "使用核数 : " << p << endl <<
             "输出文件目录 : " << OUTPUT_PATH << endl <<
             "输入文件路径 : " << INPUT_PATH << endl <<
             "网格最大值:" << maxh << endl <<
             "网格最小值:" << minh << endl;


        // int ret = mkdir(OUTPUT_PATH.c_str(), 0777);
        mkdir(OUTPUT_PATH.c_str(), 0777);

        string test_occ_path = OUTPUT_PATH + string("test_occ/");
        // int test_occ_ret = mkdir(test_occ_path.c_str(), 0777);
        mkdir(test_occ_path.c_str(), 0777);

    }


    // Define pointer to OCC Geometry
    Ng_OCC_Geometry *occ_geom;

    // Ng_Mesh *occ_mesh;

    Ng_Meshing_Parameters mp;

    TopTools_IndexedMapOfShape FMap;

    // Ng_OCC_TopTools_IndexedMapOfShape *occ_fmap = (Ng_OCC_TopTools_IndexedMapOfShape*)&FMap;

    // Result of Netgen Operations
    Ng_Result ng_res;

    if(flag ==1 ){



        // Initialise the Netgen Core library
        // Ng_Init();

        // Read in the OCC File
        MPI_Barrier(MPI_COMM_WORLD);


        string STEP_PATH = INPUT_PATH;
        occ_geom = Ng_OCC_Load_STEP(STEP_PATH.c_str());
     //   cout<<1<<INPUT_PATH<<endl;
        if (!occ_geom)
        {
            cout << "Error reading in STEP File: " << STEP_PATH << endl;
            MPI_Finalize();
            return 1;
        }
        if(id == 0)
            cout << "Successfully loaded STEP File: " << STEP_PATH << endl;


        occ_mesh = Ng_NewMesh();

        mp.uselocalh = 1;
        mp.elementsperedge = 2.0;
        mp.elementspercurve = 2.0;
        mp.maxh = maxh;
        mp.minh = minh;
        mp.grading = grading;
        mp.closeedgeenable = 0;
        mp.closeedgefact = 5.0;
        mp.optsurfmeshenable = 0;

//    mp.uselocalh = 1;
//    mp.elementsperedge = 2.0;
//    mp.elementspercurve = 2.0;
//    mp.maxh = maxh;
//    mp.minh = minh;
//    mp.fineness = 1;
//    mp.grading = 0.5;
//    mp.grading = 0.1;
//    mp.closeedgeenable = 0;
//    mp.closeedgefact = 5.0;
//    mp.optsurfmeshenable = 0;

        if(id == 0) {
            cout << "Setting Local Mesh size....." << endl;
            cout << "OCC Mesh Pointer before call = " << occ_mesh << endl;
        }
        Ng_OCC_SetLocalMeshSize(occ_geom, occ_mesh, &mp);
        if(id == 0) {
            cout << "Local Mesh size successfully set....." << endl;
            cout << "OCC Mesh Pointer after call = " << occ_mesh << endl;
            cout << "Creating Edge Mesh....." << endl;
        }

        ng_res = Ng_OCC_GenerateEdgeMesh(occ_geom, occ_mesh, &mp);
        if (ng_res != NG_OK)
        {
            Ng_DeleteMesh(occ_mesh);
            cout << "Error creating Edge Mesh.... Aborting!!" << endl;
            MPI_Finalize();
            return 1;
        }
        else
        {
            if(id == 0) {
                cout << "Edge Mesh successfully created....." << endl;
                cout << "Number of points = " << Ng_GetNP(occ_mesh) << endl;
            }
        }

        id == 0 ? cout << "Creating Surface Mesh....." << endl: cout << "";

        ng_res = Ng_OCC_GenerateSurfaceMesh(occ_geom, occ_mesh, &mp);
        //节省内存

        if (ng_res != NG_OK)
        {
            Ng_DeleteMesh(occ_mesh);
            cout << "Error creating Surface Mesh..... Aborting!!" << endl;
            MPI_Finalize();
            return 1;
        }
        else
        {
            if(id == 0) {
                cout << "Surface Mesh successfully created....." << endl;
                cout << "Number of points = " << Ng_GetNP(occ_mesh) << endl;
                cout << "Number of surface elements = " << Ng_GetNSE(occ_mesh) << endl;
            }
        }

        if(id == 0)
            cout << "Creating Volume Mesh....." << endl;
        ng_res = Ng_GenerateVolumeMesh(occ_mesh, &mp);
    }
    else if (flag==2){



        // Initialise the Netgen Core library
        // Ng_Init();

        // Read in the OCC File
        MPI_Barrier(MPI_COMM_WORLD);


        string STEP_PATH = INPUT_PATH;

        occ_mesh = Ng_CSG_GenerateVolumeMesh(STEP_PATH.c_str(),grading,maxh);

        mp.uselocalh = 1;
        mp.elementsperedge = 2.0;
        mp.elementspercurve = 2.0;
        mp.maxh = maxh;
        mp.minh = minh;
        mp.grading = grading;
        mp.closeedgeenable = 0;
        mp.closeedgefact = 5.0;
        mp.optsurfmeshenable = 0;

//    mp.uselocalh = 1;
//    mp.elementsperedge = 2.0;
//    mp.elementspercurve = 2.0;
//    mp.maxh = maxh;
//    mp.minh = minh;
//    mp.fineness = 1;
//    mp.grading = 0.5;
//    mp.grading = 0.1;
//    mp.closeedgeenable = 0;
//    mp.closeedgefact = 5.0;
//    mp.optsurfmeshenable = 0;


        if(id == 0)
            cout << "Creating Volume Mesh....." << endl;
        ng_res = Ng_GenerateVolumeMesh(occ_mesh, &mp);

    }
    else if(flag==3){

        occ_mesh = Ng_NewMesh();

        // Initialise the Netgen Core library
        // Ng_Init();

        // Read in the OCC File
        MPI_Barrier(MPI_COMM_WORLD);


        string STEP_PATH = INPUT_PATH;
        stl_geom = Ng_STL_LoadGeometry(STEP_PATH.c_str(),0);



        /*  Ng_Meshing_Parameters mp;
          mp.maxh = maxh;
          mp.uselocalh = 1;
          mp.elementsperedge = 2.0;
          mp.elementspercurve = 2.0;
          mp.maxh = maxh;
          mp.minh = minh;
          mp.grading = grading;
          mp.closeedgeenable = 0;
          mp.closeedgefact = 5.0;
          mp.optsurfmeshenable = 0;*/

        Ng_Meshing_Parameters mp;
        mp.uselocalh = 1;
        mp.elementsperedge = 2.0;
        mp.elementspercurve = 2.0;
        mp.maxh = maxh;
        mp.minh = minh;
        mp.grading = grading;
        mp.closeedgeenable = 0;
        mp.closeedgefact = 5.0;
        mp.optsurfmeshenable = 0;

        ng_res = Ng_STL_InitSTLGeometry(stl_geom);


        ng_res = Ng_STL_MakeEdges(stl_geom, occ_mesh, &mp);


        ng_res = Ng_STL_GenerateSurfaceMesh(stl_geom, occ_mesh, &mp);



      //  ng_res = Ng_GenerateVolumeMesh (mesh, &mp);

       // occ_mesh = Ng_CSG_GenerateVolumeMesh(STEP_PATH.c_str(),grading,maxh);
        ng_res = Ng_GenerateVolumeMesh(occ_mesh, &mp);


        cout << "Meshing successfully completed....!!" << endl;


//    mp.uselocalh = 1;
//    mp.elementsperedge = 2.0;
//    mp.elementspercurve = 2.0;
//    mp.maxh = maxh;
//    mp.minh = minh;
//    mp.fineness = 1;
//    mp.grading = 0.5;
//    mp.grading = 0.1;
//    mp.closeedgeenable = 0;
//    mp.closeedgefact = 5.0;
//    mp.optsurfmeshenable = 0;


        if(id == 0)
            cout << "Creating Volume Mesh....." << endl;

    }



    if(id == 0) {

        cout << "Volume Mesh successfully created....." << endl;
        cout << "Number of points = " << Ng_GetNP(occ_mesh) << endl;
        cout << "Number of volume elements = " << Ng_GetNE(occ_mesh) << endl;
        // Ng_Uniform_Refinement(occ_mesh);
        // cout << "Volume Mesh successfully created....." << endl;
        // cout << "Number of points = " << Ng_GetNP(occ_mesh) << endl;
        // cout << "Number of volume elements = " << Ng_GetNE(occ_mesh) << endl;

    }


    // if(id == 0) cout << "Saving Mesh as VOL file....." << endl;
    // int faceNum = nglib::Ng_GetNFD((nglib::Ng_Mesh*)occ_mesh);
    // int x[4];
    // for (int i = 1; i < faceNum; i++) {
    //     nglib::My_Ng_GetFaceDescriptor((nglib::Ng_Mesh*)occ_mesh, i, x);
    //     //std::cout <<"+++++++++++++++" << x[0] << "=" << x[1] << "=" << x[2] << "=" << x[3] << std::endl;

    // }

    if(id == 0)
        Ng_SaveMesh(occ_mesh, savepvname.c_str());


    if(id == 0) cout << "Generate Coarse Mesh Done..." << endl;
    MPI_Barrier(MPI_COMM_WORLD);

    if(id == 0) cout << "successful!!!" << endl;
    MPI_Finalize();

    return 0;
}

