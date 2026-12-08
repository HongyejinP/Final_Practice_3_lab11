#include "student.h"
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
// main.cpp: 테스트

// 본인이름학번의 네임스페이스안에 readWrite클래스1DataFile 함수와 parsing클래스1 함수를 정의하세요.

namespace hongyejin2649058
{
    void readWriteStudentData(std::ifstream& fin, std::ofstream& fout)
    {
        std::vector<student> v;

        while(!fin.eof())
        {
            student s;
            std::streambuf* origbuf{std::cout.rdbuf()}; // origbuf에 cout의 rdbuf를 저장해서 원본 유지하기
            std::cout.rdbuf(nullptr); //file의 내용을 읽을 때 "Enter.."가 나오지 않도록 cout의 buf는 nullptr로 비우기
            fin >> s; // s 읽고 저장
            std::cout.rdbuf(origbuf); //읽고 난 후 원상복구

            v.push_back(s); //읽은 내용을 v에 저장 (여러 s를 저)
        }
        for (const auto& vi : v)
            fout << vi; //v에 저장한 내용 출력
    }
}

//fin : 입력 파일에서 학생 정보를 읽어온다.
//v : 읽어온 학생 정보를 vector에 저장한다. (push_back)
//fout : vector에 저장된 학생 정보를 출력 파일에 기록한다.

int main()
{
    using namespace hongyejin2649058;

    std::ifstream fin{"studentData.txt"}; //studentData.txt 파일을 읽는 fin
    if(fin.fail())
    {
        std::cout << "Input file opening failed.\n";
        std::exit(1);
    }
    
    std::ofstream fout;
    std::string filename; 
    std::cout << "Enter the filename: "; 
    std::cin >> filename;
    filename = filename + ".txt";
    fout.open(filename); //입력한 filename의 file 생성 후 해당 파일을 열기

    if(fout.fail())
    {
        std::cout << "Output file opening failed.\n";
        std::exit(1);
    }

    readWriteStudentData(fin, fout); //v에 저장한 내용 입력한 filename의 file에 출력

    fin.close();
    fout.close(); //닫아주기

    return 0;
}
// -main

// 입력파일스트림객체를 선언하고 3의 텍스트파일을 열고 파일이 잘 열렸는지 확인합니다. 

// 출력파일스트림객체를 선언하고 파일명을 표준스트림으로 입력받고, 파일이 잘 열리는지 확인합니다. 

// readWrite클래스1DataFile 함수에 인자로 입력파일스트림객체와 출력파일스트림객체를 넣고 호출합니다.

// 입출력파일스트림객체와 파일의 연결을 끊어줍니다 (파일을 닫아줍니다). 