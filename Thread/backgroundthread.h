#ifndef CUSTOMTHREAD_H
#define CUSTOMTHREAD_H

#include <QThread>
#include "threadworker.h"
#include <QDebug>

class BackgroundThread: public QThread{
private:
    BackgroundThread(QObject* parent = nullptr):QThread(parent){
        thread_worker.moveToThread(this);
        this->start();
    }

    ~BackgroundThread(){
        this->quit();
        this->wait();
    }

    BackgroundThread(const BackgroundThread&) = delete;
    BackgroundThread(BackgroundThread&&) = delete;

    BackgroundThread& operator=(const BackgroundThread&) = delete;
    BackgroundThread& operator=(BackgroundThread&&) = delete;

public:
    static BackgroundThread& get_thread(){
        static BackgroundThread thread;
        return thread;
    }

public:
    ThreadWorker& get_thread_worker(){
        return thread_worker;
    }

private:
    ThreadWorker thread_worker{};
};

#endif // CUSTOMTHREAD_H
