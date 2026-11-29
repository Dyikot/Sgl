#pragma once

#include <atomic>
#include <coroutine>
#include <optional>
#include "ThreadPool.h"
#include "Dispatcher.h"

namespace Sgl
{
    /// <summary>
    /// Represents an awaiter object that wraps a task of type T, enabling coroutine suspension and resumption.
    /// Internally uses the ThreadPool to schedule and execute the asynchronous operation, allowing the coroutine
    /// to yield control while awaiting completion.
    /// </summary>
    template<typename T>
    class TaskAwaiter
    {
    public:
        explicit TaskAwaiter(Func<T> func, bool saveContext = true):
            _func(std::move(func)),
            _saveContext(saveContext)
        {}

        bool await_ready() const noexcept
        {
            return false;
        }

        void await_suspend(std::coroutine_handle<> handle)
        {
            ThreadPool::QueueTask([this, handle]
            {
                try
                {
                    _result = _func();
                }
                catch(const std::exception&)
                {
                    _exeption = std::current_exception();
                }

                if(_saveContext)
                {
                    UIThread.AddHandle(handle);
                }
                else if(handle)
                {
                    handle.resume();
                }
            });
        }

        T await_resume()
        { 
            if(_exeption)
            {
                std::rethrow_exception(_exeption);
            }

            return std::move(_result).value();
        }
    private:
        Func<T> _func;
        bool _saveContext;
        std::optional<T> _result {};
        std::exception_ptr _exeption;
    };

    /// <summary>
    /// Specialization of TaskAwaiter for void-returning tasks. Enables coroutine suspension and resumption 
    /// for asynchronous operations that do not produce a result value. Internally uses the ThreadPool to 
    /// schedule and execute the operation.
    /// </summary>
    template<>
    class TaskAwaiter<void>
    {
    public:
        explicit TaskAwaiter(Action<> action, bool saveContext = true):
            _action(std::move(action)),
            _saveContext(saveContext)
        {}

        bool await_ready() const noexcept
        {
            return false;
        }

        void await_suspend(std::coroutine_handle<> handle)
        {
            ThreadPool::QueueTask([this, handle]
            {
                try
                {
                    _action();
                }
                catch(const std::exception&)
                {
                    _exeption = std::current_exception();
                }

                if(_saveContext)
                {
                    UIThread.AddHandle(handle);
                }
                else if(handle)
                {
                    handle.resume();
                }
            });
        }

        void await_resume() 
        {
            if(_exeption)
            {
                std::rethrow_exception(_exeption);
            }
        }
    private:
        Action<> _action;
        bool _saveContext;
        std::exception_ptr _exeption;
    };

    template<typename TFunc>
    TaskAwaiter(TFunc&&) -> TaskAwaiter<std::invoke_result_t<TFunc>>;

    template<typename TFunc>
    TaskAwaiter(TFunc&&, bool) -> TaskAwaiter<std::invoke_result_t<TFunc>>;
}