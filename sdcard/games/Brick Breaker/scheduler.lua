Scheduler = {}
Scheduler.__index = Scheduler

function Scheduler:new()
    return setmetatable({
        coroutines = {}
    }, self)
end

function Scheduler:start(func)
    local co = coroutine.create(func)
    table.insert(self.coroutines, {
        co = co,
        wait = 0,
        wait_function = nil
    })
end

function Scheduler:update(delta_time)
    for i = #self.coroutines, 1, -1 do
        local c = self.coroutines[i]

        if c.wait > 0 then
            c.wait = c.wait - delta_time

        elseif c.wait_function ~= nil then
            if c.wait_function() then
                c.wait_function = nil
            else
                goto continue
            end
        else
            local success, result = coroutine.resume(c.co)

            if not success then
                table.remove(self.coroutines, i)
            elseif coroutine.status(c.co) == "dead" then
                table.remove(self.coroutines, i)
            else
                if type(result) == "number" then
                    c.wait = result
                elseif type(result) == "function" then
                    c.wait_function = result
                end
            end
        end

        ::continue::
    end
end

function wait_for_seconds(seconds)
    coroutine.yield(seconds)
end

function wait_until(condition)
    coroutine.yield(condition)
end

function wait_for_next_frame()
    coroutine.yield(0)
end