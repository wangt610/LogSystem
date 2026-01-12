#include "LogFile.hpp"
#include "AsyncLogging.hpp"
#include "Logger.hpp"

wangt::AsyncLogging *asynclog = nullptr;
void asyncWriteFile(const string &info)
{
    asynclog->append(info);
}
void asyncFlushFile()
{
    asynclog->flush();
}
void func(char ch)
{
    
    for (int i = 0; i < 10; ++i)
    {
        LOG_INFO << "main " << i << ch;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
int main()
{
    asynclog = new wangt::AsyncLogging("/home/wangt/LogSystem/log/wangt", 1024 * 10);
   
    wangt::Logger::setOutput(asyncWriteFile);
  //  wangt::Logger::setFlush(asyncFlushFile);
    asynclog->start(); 
    std::thread tha(func, 'a');
    std::thread thb(func, 'b');
    std::thread thc(func, 'c');
    tha.join();
    thb.join();
    thc.join();
    return 0;
}

// wangt::AsyncLogging *asynclog = nullptr;
// void asyncWriteFile(const string &info)
// {
// asynclog->append(info);
// }
// void asyncFlushFile()
// {
// asynclog->flush();
// }
// int main()
// {
// asynclog = new wangt::AsyncLogging("wangt",1024*10);
// wangt::Logger::setOutput(asyncWriteFile);
// wangt::Logger::setFlush(asyncFlushFile);
// asynclog->start();
// for(int i = 0;i<1000;++i)
// {
// LOG_INFO<<"main "<<i;
// std::this_thread::sleep_for(std::chrono::milliseconds(200));
// }
// return 0;
// }

// wangt::LogFile logfile("/home/wangt/LogSystem/log/wangt", 1024 * 128);

// void writeFile(const string &msg)
// {
//     logfile.append(msg);
// }
// void flushFile()
// {
//     logfile.flush();
// }
// int main()
// {

//     wangt::Logger::setLogLevel(wangt::LOG_LEVEL::TRACE);
//     wangt::Logger::setOutput(writeFile);
//     wangt::Logger::setFlush(flushFile);
//     for (int i = 0; i < 100000; ++i)
//     {
//         LOG_TRACE << i;
//     }
//     return 0;
// }
// LOG_INFO<<"heelo";

// wangt::AppendFile appfile("mylog.log");
// string s("hello");
// appfile.append(s);
// appfile.append("log.log \n", 9);
// appfile.flush();
// LOG_INFO<<"HEELO";
//  const wangt::LOG_LEVEL le=wangt::LOG_LEVEL::INFO;
//     wangt::Logger s1(le,__FILE__,__func__,__LINE__);
//      s1.stream()<<"wangt";
//  wangt::LOG_LEVEL le=wangt::LOG_LEVEL::INFO;
//  wangt::LogMessage l1(le,__FILE__,__func__,__LINE__);
//  l1<<"hello want";
//  cout<<l1.toString()<<endl;
// l1<<"hello world";
//  wangt::LOG_LEVEL le=wangt::LOG_LEVEL::INFO;
//   cout<<le;
//  wangt::Timestamp s1;
//  s1.now();
//  string s=s1.toFormattedString();
//  cout<<s<<endl;